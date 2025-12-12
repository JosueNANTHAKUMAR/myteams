/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** create_command
*/

#include "reply.h"
#include "my.h"
#include <string.h>
#include <stdio.h>

static void list_teams(server_t *server, client_t *client)
{
    team_t *team = NULL;
    char uuid_str[UUID_STR_LEN] = {0};

    dprintf(client->sock_fd, "412");
    uuid_unparse(team->uuid, uuid_str);
    SLIST_FOREACH(team, &server->teams, next)
        dprintf(client->sock_fd, "name: %s uuid: %s\n", team->name, uuid_str);
}

static void list_channels(server_t *server, client_t *client)
{
    channel_t *channel = NULL;
    team_t *team = find_team_from_uuid(server, server->context.team_uuid);
    char uuid_str[UUID_STR_LEN] = {0};

    if (team == NULL) {
        dprintf(client->sock_fd, "501");
        return;
    }
    dprintf(client->sock_fd, "412");
    uuid_unparse(channel->uuid, uuid_str);
    SLIST_FOREACH(channel, &team->channels, next)
        dprintf(client->sock_fd, "name: %s uuid: %s\n", channel->name,
        uuid_str);
}

static void list_threads(server_t *server, client_t *client)
{
    thread_t *thread = NULL;
    channel_t *channel = find_channel_from_uuid(server,
    server->context.team_uuid, server->context.channel_uuid);
    char uuid_str[UUID_STR_LEN] = {0};

    if (channel == NULL) {
        dprintf(client->sock_fd, "502");
        return;
    }
    dprintf(client->sock_fd, "412");
    uuid_unparse(thread->uuid, uuid_str);
    SLIST_FOREACH(thread, &channel->threads, next)
        dprintf(client->sock_fd, "title: %s uuid: %s\n",
        thread->title, uuid_str);
}

static void list_replys(server_t *server, client_t *client)
{
    reply_t *reply = NULL;
    thread_t *thread = find_thread_from_uuid(server, server->context.team_uuid,
    server->context.channel_uuid, server->context.thread_uuid);

    if (thread == NULL) {
        dprintf(client->sock_fd, "502");
        return;
    }
    dprintf(client->sock_fd, "412");
    SLIST_FOREACH(reply, &thread->replys, next)
        dprintf(client->sock_fd, "%s: %s\n", reply->user->username,
        reply->message);
}

void list_command(server_t *server, __attribute__((unused))
char *line, client_t *client)
{
    if (client->user == NULL) {
        dprintf(client->sock_fd, "320");
        return;
    }
    if (server->context.context == NONE)
        list_teams(server, client);
    if (server->context.context == TEAM)
        list_channels(server, client);
    if (server->context.context == CHANNEL)
        list_threads(server, client);
    if (server->context.context == THREAD)
        list_replys(server, client);
}
