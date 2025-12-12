/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** use_commands
*/

#include "thread.h"
#include <string.h>
#include <stdio.h>

void subscribe_user(client_t *client, team_t *team)
{
    char team_uuid_str[UUID_STR_LEN] = {0};
    char user_uuid_str[UUID_STR_LEN] = {0};

    uuid_copy(team->users[team->nb_users], client->user->uuid);
    team->nb_users += 1;
    uuid_copy(client->user->teams[client->user->nb_teams], team->uuid);
    client->user->nb_teams += 1;
    uuid_unparse(team->uuid, team_uuid_str);
    uuid_unparse(client->user->uuid, user_uuid_str);
    server_event_user_subscribed(team_uuid_str, user_uuid_str);
}

bool check_team_rights(user_t *user, uuid_t team)
{
    for (int i = 0; i < user->nb_teams; i++)
        if (!uuid_compare(user->teams[i], team))
            return true;
    return false;
}

void select_use(server_t *server, uuid_t context_uuid, client_t *client)
{
    if (server->context.context == NONE) {
        uuid_copy(server->context.team_uuid, context_uuid);
        server->context.context = TEAM;
        dprintf(client->sock_fd, "413");
        return;
    }
    if (server->context.context == TEAM) {
        uuid_copy(server->context.channel_uuid, context_uuid);
        server->context.context = CHANNEL;
        dprintf(client->sock_fd, "414");
        return;
    }
    if (server->context.context == CHANNEL) {
        uuid_copy(server->context.thread_uuid, context_uuid);
        server->context.context = THREAD;
        dprintf(client->sock_fd, "415");
    }
}

void use_commands(server_t *server, char *line, client_t *client)
{
    char *arg = remove_command(line);
    uuid_t context_uuid;

    if (arg[0] == '\0') {
        server->context.context = NONE;
        dprintf(client->sock_fd, "412");
        return;
    }
    if (client->user == NULL) {
        dprintf(client->sock_fd, "320");
        return;
    }
    if (uuid_parse(arg, context_uuid) == -1) {
        dprintf(client->sock_fd, "320");
        return;
    }
    select_use(server, context_uuid, client);
}
