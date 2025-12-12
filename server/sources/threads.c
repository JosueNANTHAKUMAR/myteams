/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** threads
*/

#include "thread.h"
#include <fcntl.h>
#include <dlfcn.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

thread_t *find_thread_from_uuid(server_t *server, uuid_t team_uuid,
uuid_t channel_uuid, uuid_t thread_uuid)
{
    team_t *team_it = NULL;
    channel_t *channel_it = NULL;
    thread_t *thread_it = NULL;

    SLIST_FOREACH(team_it, &server->teams, next)
        if (!uuid_compare(team_uuid, team_it->uuid))
            break;
    if (team_it == NULL)
        return NULL;
    SLIST_FOREACH(channel_it, &team_it->channels, next)
        if (!uuid_compare(channel_it->uuid, channel_uuid))
            break;
    if (channel_it == NULL)
        return NULL;
    SLIST_FOREACH(thread_it, &channel_it->threads, next)
        if (!uuid_compare(thread_it->uuid, thread_uuid))
            return thread_it;
    return NULL;
}

thread_t *create_thread(char *body, char *title, user_t *user,
channel_t *channel)
{
    thread_t *thread = malloc(sizeof(thread_t));
    char uuid_str[37];
    char channel_uuid_str[37];
    char user_uuid_str[37];

    if (thread == NULL)
        exit_programme(NULL, 84, "malloc failed while creating a thread");
    uuid_copy(thread->channel_uuid, channel->uuid);
    uuid_copy(thread->team_uuid, channel->team_uuid);
    strcpy(thread->body, body);
    strcpy(thread->title, title);
    SLIST_INIT(&thread->replys);
    uuid_generate(thread->uuid);
    thread->next.sle_next = NULL;
    uuid_unparse(thread->uuid, uuid_str);
    uuid_unparse(channel->uuid, channel_uuid_str);
    uuid_unparse(user->uuid, user_uuid_str);
    server_event_thread_created(channel_uuid_str,
    uuid_str, user_uuid_str, title, body);
    return thread;
}

void load_threads(server_t *server)
{
    int fd = open("saves/threads.data", O_RDONLY);
    int bytes = 0;
    thread_t *thread = malloc(sizeof(thread_t));
    channel_t *channel = NULL;

    if (fd == -1)
        exit_programme(server, 84, "open threads data failed while reading");
    while (1) {
        bytes = read(fd, thread, sizeof(thread_t));
        if (bytes == 0 || bytes == -1)
            break;
        channel = find_channel_from_uuid(server, thread->team_uuid,
        thread->channel_uuid);
        if (channel == NULL)
            exit_programme(server, 84, "can't find channel in loading thread");
        SLIST_INSERT_HEAD(&channel->threads, thread, next);
        thread = malloc(sizeof(thread_t));
    }
    free(thread);
    close(fd);
}

static void norme_save(int fd, channel_t *channel)
{
    thread_t *thread = NULL;

    SLIST_FOREACH(thread, &channel->threads, next) {
        write(fd, thread, sizeof(thread_t));
        SLIST_INIT(&channel->threads);
    }
}

void save_threads(server_t *server)
{
    int fd = open("saves/threads.data", O_WRONLY | O_TRUNC | O_CREAT);
    team_t *team = NULL;
    channel_t *channel = NULL;

    if (fd == -1)
        exit_programme(server, 84, "open threads data failed while saving");
    SLIST_FOREACH(team, &server->teams, next)
        SLIST_FOREACH(channel, &team->channels, next)
            norme_save(fd, channel);
    close(fd);
}
