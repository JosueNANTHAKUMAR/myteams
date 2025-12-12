/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** private_message
*/

#include "private_msg.h"
#include <fcntl.h>
#include <dlfcn.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

private_msg_t *create_private_msg(server_t *server, char *body, user_t *sender,
user_t *receiver)
{
    private_msg_t *private_msg = malloc(sizeof(private_msg_t));
    char sender_uuid_str[37];
    char receiver_uuid_str[37];

    if (private_msg == NULL)
        exit_programme(server, 84,
        "malloc failed while creating a private_msg");
    uuid_copy(private_msg->users_uuid[CREATOR], sender->uuid);
    uuid_copy(private_msg->users_uuid[RECEIVER], receiver->uuid);
    strcpy(private_msg->message, body);
    private_msg->next.sle_next = NULL;
    uuid_unparse(sender->uuid, sender_uuid_str);
    uuid_unparse(receiver->uuid, receiver_uuid_str);
    private_msg->user = sender;
    server_event_private_message_sended(sender_uuid_str, receiver_uuid_str,
    body);
    return private_msg;
}

void load_private_msgs(server_t *server)
{
    int fd = open("saves/private_msgs.data", O_RDONLY);
    int bytes = 0;
    private_msg_t *private_msg = malloc(sizeof(private_msg_t));
    discussion_t *discussion = NULL;

    if (fd == -1 || private_msg == NULL)
        exit_programme(server, 84,
        "open private_msgs data failed while reading");
    while (1) {
        bytes = read(fd, private_msg, sizeof(private_msg_t));
        if (bytes == 0 || bytes == -1)
            break;
        discussion = find_discussion_from_uuids(server,
        private_msg->users_uuid[0], private_msg->users_uuid[0]);
        SLIST_INSERT_HEAD(&discussion->private_messages, private_msg, next);
        private_msg = malloc(sizeof(private_msg_t));
    }
    free(private_msg);
    close(fd);
}

void save_private_msgs(server_t *server)
{
    int fd = open("saves/private_msgs.data", O_WRONLY | O_TRUNC | O_CREAT);
    private_msg_t *private_msg = NULL;
    discussion_t *discussion = NULL;

    if (fd == -1)
        exit_programme(server, 84,
        "open private_msgs data failed while saving");
    SLIST_FOREACH(discussion, &server->discussions, next)
        SLIST_FOREACH(private_msg, &discussion->private_messages, next)
            write(fd, private_msg, sizeof(private_msg_t));
    close(fd);
}
