/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** create_command
*/

#include "reply.h"
#include "my.h"
#include <string.h>
#include <stdio.h>

static void add_reply(server_t *server, char **args, client_t *client)
{
    thread_t *thread = find_thread_from_uuid(server, server->context.team_uuid,
    server->context.channel_uuid, server->context.thread_uuid);

    if (thread == NULL) {
        dprintf(client->sock_fd, "503");
        return;
    }
    SLIST_INSERT_HEAD(&thread->replys, create_reply(server, args[0],
    client->user, thread), next);
    dprintf(client->sock_fd, "415");
}

static void add_channel(server_t *server, char **args, client_t *client)
{
    team_t *team = find_team_from_uuid(server, server->context.team_uuid);
    channel_t *channel = NULL;

    if (team == NULL) {
        dprintf(client->sock_fd, "501");
        return;
    }
    SLIST_FOREACH(channel, &team->channels, next)
        if (!strcmp(args[0], channel->name)) {
            dprintf(client->sock_fd, "505");
            return;
        }
    SLIST_INSERT_HEAD(&team->channels, create_channel(args[1], args[0], team,
    server), next);
    dprintf(client->sock_fd, "413");
}

static void add_thread(server_t *server, char **args, client_t *client)
{
    channel_t *channel = find_channel_from_uuid(server,
    server->context.team_uuid, server->context.channel_uuid);
    thread_t *thread = NULL;

    if (channel == NULL) {
        dprintf(client->sock_fd, "502");
        return;
    }
    SLIST_FOREACH(thread, &channel->threads, next)
        if (!strcmp(args[0], thread->title)) {
            dprintf(client->sock_fd, "505");
            return;
        }
    SLIST_INSERT_HEAD(&channel->threads, create_thread(args[1], args[0],
    client->user, channel), next);
    dprintf(client->sock_fd, "414");
}

static void select_create(server_t *server, char **args, client_t *client)
{
    if (server->context.context == THREAD && my_boardlen(args) == 1) {
        add_reply(server, args, client);
        return;
    }
    if (my_boardlen(args) == 2) {
        dprintf(client->sock_fd, "800");
        return;
    }
    if (server->context.context == TEAM) {
        add_channel(server, args, client);
    }
    if (server->context.context == CHANNEL) {
        add_thread(server, args, client);
    }
}

void create_command(server_t *server, char *line, client_t *client)
{
    char **args = my_str_to_word_array(remove_command(line), ' ');
    team_t *team = NULL;

    if (client->user == NULL) {
        dprintf(client->sock_fd, "320");
        return;
    }
    if (my_boardlen(args) == 0) {
        dprintf(client->sock_fd, "800");
        return;
    }
    if (server->context.context == NONE && my_boardlen(args) == 1) {
        team = create_team(args[1], args[0], server, client->user);
        SLIST_INSERT_HEAD(&server->teams, team, next);
        uuid_copy(client->user->teams[client->user->nb_teams], team->uuid);
        client->user->nb_teams += 1;
        return;
    }
    select_create(server, args, client);
}
