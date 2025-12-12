/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** discussion
*/

#include "private_msg.h"
#include <fcntl.h>
#include <dlfcn.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

discussion_t *find_discussion_from_uuids(server_t *server, uuid_t user,
uuid_t other)
{
    discussion_t *discussion = NULL;

    SLIST_FOREACH(discussion, &server->discussions, next) {
        if ((!uuid_compare(discussion->users_uuid[0], user) ||
        !uuid_compare(discussion->users_uuid[1], user)) &&
        (!uuid_compare(discussion->users_uuid[0], other) ||
        !uuid_compare(discussion->users_uuid[1], other)) )
            return discussion;
    }
    return NULL;
}

discussion_t *create_discussion(server_t *server, char *body, user_t *sender,
user_t *receiver)
{
    discussion_t *discussion = malloc(sizeof(discussion_t));

    if (discussion == NULL)
        exit_programme(server, 84, "malloc failed while creating a discussion");
    SLIST_INIT(&discussion->private_messages);
    uuid_copy(discussion->users_uuid[0], sender->uuid);
    uuid_copy(discussion->users_uuid[1], receiver->uuid);
    SLIST_INSERT_HEAD(&discussion->private_messages,
    create_private_msg(server, body, sender, receiver), next);
    discussion->next.sle_next = NULL;
    return discussion;
}

void load_discussions(server_t *server)
{
    int fd = open("saves/discussions.data", O_RDONLY);
    int bytes = 0;
    discussion_t *discussion = malloc(sizeof(discussion_t));

    if (fd == -1 || discussion == NULL)
        exit_programme(server,
        84, "open discussions data failed while reading");
    while (1) {
        bytes = read(fd, discussion, sizeof(discussion_t));
        if (bytes == 0 || bytes == -1)
            break;
        SLIST_INIT(&discussion->private_messages);
        SLIST_INSERT_HEAD(&server->discussions, discussion, next);
        discussion = malloc(sizeof(discussion_t));
    }
    free(discussion);
    close(fd);
}

void save_discussions(server_t *server)
{
    int fd = open("saves/discussions.data", O_WRONLY | O_TRUNC | O_CREAT);
    discussion_t *discussion_it = NULL;

    if (fd == -1)
        exit_programme(server, 84, "open discussions data failed while saving");
    SLIST_FOREACH(discussion_it, &server->discussions, next)
        write(fd, discussion_it, sizeof(discussion_t));
    SLIST_INIT(&server->discussions);
    close(fd);
}
