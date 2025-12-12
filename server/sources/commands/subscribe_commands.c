/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** subscribe_commands
*/

#include "team.h"
#include "logging_server.h"
#include <string.h>
#include <stdio.h>

static user_t *check_if_user_exists(server_t *server, uuid_t uuid)
{
    user_t *user = NULL;

    SLIST_FOREACH(user, &server->users, next)
        if (!uuid_compare(uuid, user->uuid))
            return user;
    return NULL;
}

void subscribe_command(server_t *server, char *line, client_t *client)
{
    char *team_uuid_str = remove_command(line);
    uuid_t uuid;
    team_t *team = NULL;

    if (client->user == NULL) {
        dprintf(client->sock_fd, "320");
        return;
    }
    if (uuid_parse(team_uuid_str, uuid) == -1) {
        dprintf(client->sock_fd, "800");
        return;
    }
    team = find_team_from_uuid(server, uuid);
    if (team == NULL) {
        dprintf(client->sock_fd, "800");
        return;
    }
    subscribe_user(client, team);
}

static void list_subscribed_teams(server_t *server, client_t *client)
{
    team_t *team = NULL;

    dprintf(client->sock_fd, "412");
    for (int i = 0; i < client->user->nb_teams; i++) {
        team = find_team_from_uuid(server, client->user->teams[i]);
        if (team != NULL)
            dprintf(client->sock_fd, "team name: %s\n", team->name);
    }
}

static void list_subscribed_users(server_t *server, client_t *client,
team_t *team)
{
    user_t *user = NULL;

    dprintf(client->sock_fd, "412");
    for (int i = 0; i < team->nb_users; i++) {
        user = check_if_user_exists(server, team->users[i]);
        if (user != NULL)
            dprintf(client->sock_fd, "username: %s\n", user->username);
    }
}

void subcribed_command(server_t *server, char *line, client_t *client)
{
    char *team_uuid_str = remove_command(line);
    uuid_t uuid;
    team_t *team = NULL;

    if (client->user == NULL) {
        dprintf(client->sock_fd, "320");
        return;
    }
    if (team_uuid_str[0] == '\0' || strlen(team_uuid_str) != 36) {
        list_subscribed_teams(server, client);
        return;
    }
    uuid_parse(team_uuid_str, uuid);
    team = find_team_from_uuid(server, uuid);
    if (team == NULL) {
        dprintf(client->sock_fd, "800");
        return;
    }
    list_subscribed_users(server, client, team);
}
