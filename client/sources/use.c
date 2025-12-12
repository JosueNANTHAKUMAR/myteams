/*
** EPITECH PROJECT, 2023
** teams
** File description:
** use
*/

#include "client_server.h"
#include "logging_client.h"
#include <string.h>
#include <unistd.h>
#include <uuid/uuid.h>
#include <stdio.h>
#include <dlfcn.h>

void use(client_server_t *server, char *line)
{
    char protocode[3] = {0};

    if (dprintf(server->sock_fd, line) == -1)
        exit_programme(server, 84, "write use command failed");
    if (read(server->sock_fd, &protocode, 3) == -1)
        exit_programme(server, 84, "read user protocode failed for use");
    if (strcmp(protocode, "320") == 0)
        client_error_unauthorized();
}
