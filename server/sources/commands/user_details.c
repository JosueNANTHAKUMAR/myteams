/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** user_details
*/

#include "server.h"
#include "logging_server.h"
#include <stdio.h>
#include <string.h>
#include "team.h"

static user_t *check_if_user_exists(server_t *server, uuid_t uuid)
{
    user_t *user = NULL;

    SLIST_FOREACH(user, &server->users, next)
        if (!uuid_compare(uuid, user->uuid))
            return user;
    return NULL;
}

void user_details_bis(server_t *server, client_t *client, user_t *user)
{
    for (int i = 0; i < user->nb_teams; i++)
        dprintf(client->sock_fd, "\t%s\n",
        find_team_from_uuid(server, user->teams[i])->name);
}

void user_details(server_t *server, char *line, client_t *client)
{
    char *user_uuid_str = remove_command(line);
    uuid_t uuid;
    user_t *user = NULL;

    if (client->user == NULL) {
        dprintf(client->sock_fd, "320");
        return;
    }
    if (user_uuid_str[0] == '\0' || strlen(user_uuid_str) != 36) {
        dprintf(client->sock_fd, "800");
        return;
    }
    uuid_parse(user_uuid_str, uuid);
    if ((user = check_if_user_exists(server, uuid)) == NULL) {
        dprintf(client->sock_fd, "500");
        return;
    }
    dprintf(client->sock_fd, "412username:%s\n teams:\n",
    user->username);
    user_details_bis(server, client, user);
}
