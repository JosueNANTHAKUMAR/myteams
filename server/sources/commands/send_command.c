/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** send_command
*/

#include "server.h"
#include "private_msg.h"
#include "logging_server.h"
#include "my.h"
#include <string.h>
#include <stdio.h>

void select_users(server_t *server, char **args, client_t *client,
uuid_t receiver)
{
    user_t *user = NULL;
    discussion_t *discussion = NULL;

    SLIST_FOREACH(user, &server->users, next)
        if (!uuid_compare(user->uuid, receiver))
            break;
    if (user == NULL) {
        dprintf(client->sock_fd, "800");
        return;
    }
    discussion = find_discussion_from_uuids(server, user->uuid,
    client->user->uuid);
    if (discussion == NULL) {
        SLIST_INSERT_HEAD(&server->discussions, create_discussion(server,
        args[1], client->user, user), next);
        return;
    }
    SLIST_INSERT_HEAD(&discussion->private_messages, create_private_msg(server,
    args[1], client->user, user), next);
}

void send_command(server_t *server, char *line, client_t *client)
{
    char **args = my_str_to_word_array(remove_command(line), ' ');
    uuid_t receiver;


    if (client->user == NULL) {
        dprintf(client->sock_fd, "320");
        return;
    }
    if (my_boardlen(args) != 2 || uuid_parse(args[0], receiver) == -1) {
        dprintf(client->sock_fd, "800");
        return;
    }
    select_users(server, args, client, receiver);
}
