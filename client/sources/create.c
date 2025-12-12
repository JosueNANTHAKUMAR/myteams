/*
** EPITECH PROJECT, 2023
** teams
** File description:
** create
*/

#include "client_server.h"
#include "logging_client.h"
#include <uuid/uuid.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>

void conditionnal(client_server_t *server, char *protocode, char *name,
char *desc)
{
    char fst_uuid[UUID_STR_LEN] = {0};
    char scd_uuid[UUID_STR_LEN] = {0};
    char thd_uuid[UUID_STR_LEN] = {0};

    read(server->sock_fd, &fst_uuid, UUID_STR_LEN);
    if (strcmp(protocode, "412") == 0)
        client_event_team_created(fst_uuid, name, desc);
    if (strcmp(protocode, "413") == 0)
        client_event_channel_created(fst_uuid, name, desc);
    read(server->sock_fd, &scd_uuid, UUID_STR_LEN);
    if (strcmp(protocode, "415") == 0) {
        read(server->sock_fd, &thd_uuid, UUID_STR_LEN);
        client_event_thread_reply_received(fst_uuid, scd_uuid, thd_uuid, name);
    }
}

void create(client_server_t *server, char *line)
{
    char protocode[3] = {0};
    char *desc = strtok(NULL, "");
    char *name = remove_command(line);

    if (dprintf(server->sock_fd, line) == -1)
        exit_programme(server, 84, "write create command failed");
    if (read(server->sock_fd, &protocode, 3) == -1)
        exit_programme(server, 84, "read user protocode failed for create");
    if (strcmp(protocode, "320") == 0)
        client_error_unauthorized();
    if (strcmp(protocode, "501") == 0)
        client_error_unknown_team(name);
    if (strcmp(protocode, "502") == 0)
        client_error_unknown_channel(name);
    if (strcmp(protocode, "503") == 0)
        client_error_unknown_thread(name);
    if (strcmp(protocode, "505") == 0)
        client_error_unknown_team(name);
    conditionnal(server, protocode, name, desc);
}
