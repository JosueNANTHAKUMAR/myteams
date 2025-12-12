/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** channel
*/

#include "channel.h"
#include "logging_server.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <dlfcn.h>
#include <string.h>

channel_t *find_channel_from_uuid(server_t *server, uuid_t team_uuid,
uuid_t channel_uuid)
{
    team_t *team_it = NULL;
    channel_t *channel_it = NULL;

    SLIST_FOREACH(team_it, &server->teams, next)
        if (!uuid_compare(team_uuid, team_it->uuid))
            break;
    if (team_it == NULL)
        return NULL;
    SLIST_FOREACH(channel_it, &team_it->channels, next)
        if (!uuid_compare(channel_it->uuid, channel_uuid))
            return channel_it;
    return NULL;
}

channel_t *create_channel(char *description, char *name, team_t *team,
server_t *server)
{
    channel_t *channel = malloc(sizeof(channel_t));
    char uuid_str[37];
    char team_uuid_str[37];

    if (channel == NULL)
        exit_programme(server, 84, "malloc failed chile creating a channel");
    uuid_copy(channel->team_uuid, team->uuid);
    strcpy(channel->description, description);
    strcpy(channel->name, name);
    SLIST_INIT(&channel->threads);
    uuid_generate(channel->uuid);
    channel->next.sle_next = NULL;
    uuid_unparse(channel->uuid, uuid_str);
    uuid_unparse(team->uuid, team_uuid_str);
    server_event_channel_created(team_uuid_str, uuid_str, name);
    return channel;
}

void load_channels(server_t *server)
{
    int fd = open("saves/channels.data", O_RDONLY);
    channel_t *channel = malloc(sizeof(channel_t));
    team_t *team = NULL;
    int bytes = 0;

    if (fd == -1)
        exit_programme(server, 84, "open channels data failed while reading");
    while (1) {
        bytes = read(fd, channel, sizeof(channel_t));
        if (bytes == 0 || bytes == -1)
            break;
        team = find_team_from_uuid(server, channel->team_uuid);
        if (team == NULL)
            exit_programme(server, 84, "can't find team while loading channel");
        SLIST_INSERT_HEAD(&team->channels, channel, next);
        channel = malloc(sizeof(channel_t));
    }
    free(channel);
    close(fd);
}

void save_channels(server_t *server)
{
    int fd = open("saves/channels.data", O_WRONLY | O_TRUNC | O_CREAT);
    team_t *team_it = NULL;
    channel_t *channel_it = NULL;

    if (fd == -1)
        exit_programme(server, 84, "open channels data failed while saving");
    SLIST_FOREACH(team_it, &server->teams, next) {
        SLIST_FOREACH(channel_it, &team_it->channels, next)
            write(fd, channel_it, sizeof(channel_t));
        SLIST_INIT(&team_it->channels);
    }
    close(fd);
}
