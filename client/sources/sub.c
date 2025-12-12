/*
** EPITECH PROJECT, 2023
** teams
** File description:
** sub
*/

#include "client_server.h"
#include "logging_client.h"
#include <unistd.h>
#include <string.h>
#include <uuid/uuid.h>
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>

static void team_user(int fd)
{
    char user_uuid[UUID_STR_LEN] = {0};
    char user_name[MAX_NAME_LENGTH] = {0};
    char user_status[1] = {0};

    while (read(fd, &user_uuid, UUID_STR_LEN) != -1) {
        read(fd, &user_name, MAX_NAME_LENGTH);
        read(fd, &user_status, 1);
        client_print_users(user_uuid, user_name, atoi(user_status));
    }
}

static void subs_team(int fd)
{
    char team_uuid[UUID_STR_LEN] = {0};
    char team_name[MAX_NAME_LENGTH] = {0};
    char team_description[MAX_DESCRIPTION_LENGTH] = {0};

    while (read(fd, &team_uuid, UUID_STR_LEN) != -1) {
        read(fd, &team_name, MAX_NAME_LENGTH);
        read(fd, &team_description, MAX_DESCRIPTION_LENGTH);
        client_print_teams(team_uuid, team_name, team_description);
    }
}

void subscribe(client_server_t *server, char *line)
{
    char *team_uuid = remove_command(line);
    char protocode[3] = {0};
    char user_uuid[UUID_STR_LEN] = {0};

    if (dprintf(server->sock_fd, line) == -1)
        exit_programme(server, 84, "write subscribe command failed");
    if (read(server->sock_fd, &protocode, 3) == -1)
        exit_programme(server, 84, "read user protocode failed for subscibe");
    if (strcmp(protocode, "320") == 0)
        client_error_unauthorized();
    else if (strcmp(protocode, "501") == 0)
        client_error_unknown_team(team_uuid);
    else {
        read(server->sock_fd, &user_uuid, UUID_STR_LEN);
        client_print_subscribed(user_uuid, team_uuid);
    }
}

void unsubscribe(client_server_t *server, char *line)
{
    char *team_uuid = remove_command(line);
    char protocode[3] = {0};
    char user_uuid[UUID_STR_LEN] = {0};

    if (dprintf(server->sock_fd, line) == -1)
        exit_programme(server, 84, "write unsubscribe command failed");
    if (read(server->sock_fd, &protocode, 3) == -1)
        exit_programme(server, 84, "read user protocode failed for unsubscibe");
    if (strcmp(protocode, "320") == 0)
        client_error_unauthorized();
    else if (strcmp(protocode, "501") == 0)
        client_error_unknown_team(team_uuid);
    else {
        read(server->sock_fd, &user_uuid, UUID_STR_LEN);
        client_print_unsubscribed(user_uuid, team_uuid);
    }
}

void subscribed(client_server_t *server, char *line)
{
    char *team_uuid = remove_command(line);
    char protocode[3] = {0};

    if (dprintf(server->sock_fd, line) == -1)
        exit_programme(server, 84, "write unsubscribe command failed");
    if (read(server->sock_fd, &protocode, 3) == -1)
        exit_programme(server, 84, "read user protocode failed for unsubscibe");
    if (strcmp(protocode, "320") == 0)
        client_error_unauthorized();
    if (team_uuid[0] != 0 && strcmp(protocode, "501") == 0)
        client_error_unknown_team(team_uuid);
    else if (team_uuid[0] != 0)
        team_user(server->sock_fd);
    else
        subs_team(server->sock_fd);
}
