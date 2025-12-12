/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** messages_command
*/

#include "server.h"
#include "logging_server.h"
#include <string.h>
#include <stdio.h>
#include "private_msg.h"

static user_t *check_if_user_exists(server_t *server, uuid_t uuid)
{
    user_t *user = NULL;

    SLIST_FOREACH(user, &server->users, next)
        if (!uuid_compare(uuid, user->uuid))
            return user;
    return NULL;
}

static void show_discussion(server_t *server, client_t *client, user_t *user)
{
    discussion_t *discussion = find_discussion_from_uuids(server,
    client->user->uuid, user->uuid);
    private_msg_t *message = NULL;

    if (discussion == NULL) {
        dprintf(client->sock_fd, "500");
        return;
    }
    dprintf(client->sock_fd, "412");
    SLIST_FOREACH(message, &discussion->private_messages, next)
        dprintf(client->sock_fd, "%s: %s\n", message->user->username,
        message->message);
}

void messages_command(server_t *server, char *line, client_t *client)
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
    show_discussion(server, client, user);
}
