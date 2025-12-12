/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** user_list_command
*/

#include "server.h"
#include "logging_server.h"
#include <stdio.h>

void user_list(server_t *server, __attribute__((unused)) char *line,
client_t *client)
{
    user_t *user_it = NULL;

    if (client->user == NULL) {
        dprintf(client->sock_fd, "412");
        return;
    }
    dprintf(client->sock_fd, "320");
    SLIST_FOREACH(user_it, &server->users, next)
        dprintf(client->sock_fd, "%s\n", user_it->username);
}
