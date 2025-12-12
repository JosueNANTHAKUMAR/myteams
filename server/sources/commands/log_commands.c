/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** log_commands
*/

#include "server.h"
#include "logging_server.h"
#include <string.h>
#include <dlfcn.h>
#include <unistd.h>
#include <stdlib.h>

void log_user(server_t *server, char *line, client_t *client)
{
    user_t *user_it = NULL;
    char *username = remove_command(line);
    char user_uuid[UUID_STR_LEN] = {0};

    if (client->user != NULL)
        return;
    SLIST_FOREACH(user_it, &server->users, next) {
        if (!strcmp(user_it->username, username)) {
            client->user = user_it;
            user_it->logged = true;
            uuid_unparse(client->user->uuid, user_uuid);
            server_event_user_logged_in(user_uuid);
            write(client->sock_fd, &client->user->uuid, sizeof(uuid_t));
            return;
        }
    }
    client->user = create_user(username, server);
    SLIST_INSERT_HEAD(&server->users, client->user, next);
    write(client->sock_fd, &client->user->uuid, sizeof(uuid_t));
}

void logout_user(__attribute__((unused)) server_t *server,
__attribute__((unused)) char *line, client_t *client)
{
    char uuid_str[UUID_STR_LEN] = {0};

    if (client->user == NULL)
        return;
    uuid_unparse(client->user->uuid, uuid_str);
    client->user->logged = false;
    client->user = NULL;
    close(client->sock_fd);
    SLIST_REMOVE(&server->clients, client, client_s, next);
    free(client);
    server_event_user_logged_out(uuid_str);
}
