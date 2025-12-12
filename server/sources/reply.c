/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** reply
*/

#include "reply.h"
#include <fcntl.h>
#include <dlfcn.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

reply_t *create_reply(server_t *server, char *body, user_t *user,
thread_t *thread)
{
    reply_t *reply = malloc(sizeof(reply_t));
    char thread_uuid_str[37];
    char user_uuid_str[37];

    if (reply == NULL)
        exit_programme(server, 84, "malloc failed while creating a reply");
    uuid_copy(reply->channel_uuid, thread->channel_uuid);
    uuid_copy(reply->team_uuid, thread->team_uuid);
    uuid_copy(reply->thread_uuid, thread->uuid);
    strcpy(reply->message, body);
    reply->next.sle_next = NULL;
    uuid_unparse(reply->thread_uuid, thread_uuid_str);
    uuid_unparse(user->uuid, user_uuid_str);
    reply->user = user;
    server_event_reply_created(thread_uuid_str, user_uuid_str, body);
    return reply;
}

void load_replys(server_t *server)
{
    int fd = open("saves/replys.data", O_RDONLY);
    int bytes = 0;
    reply_t *reply = malloc(sizeof(reply_t));
    thread_t *thread = NULL;

    if (fd == -1 || reply == NULL)
        exit_programme(server, 84, "open replys data failed while reading");
    while (1) {
        bytes = read(fd, reply, sizeof(reply_t));
        if (bytes == 0 || bytes == -1)
            break;
        thread = find_thread_from_uuid(server, reply->team_uuid,
        reply->thread_uuid, reply->thread_uuid);
        if (thread == NULL)
            exit_programme(server, 84, "can't find thread while loading reply");
        SLIST_INSERT_HEAD(&thread->replys, reply, next);
        reply = malloc(sizeof(reply_t));
    }
    free(reply);
    close(fd);
}

static void norme_save(int fd, channel_t *channel)
{
    thread_t *thread = NULL;
    reply_t *reply = NULL;

    SLIST_FOREACH(thread, &channel->threads, next) {
        SLIST_FOREACH(reply, &thread->replys, next)
            write(fd, reply, sizeof(reply_t));
        SLIST_INIT(&thread->replys);
    }
}

void save_replys(server_t *server)
{
    int fd = open("saves/replys.data", O_WRONLY | O_TRUNC | O_CREAT);
    team_t *team = NULL;
    channel_t *channel = NULL;

    if (fd == -1)
        exit_programme(server, 84, "open threads data failed while saving");
    SLIST_FOREACH(team, &server->teams, next)
        SLIST_FOREACH(channel, &team->channels, next)
            norme_save(fd, channel);
    close(fd);
}
