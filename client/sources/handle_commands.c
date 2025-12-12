/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** handle_commands
*/

#include "client_commands.h"
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *remove_command(char *buffer)
{
    while (*buffer != '\0' && *buffer != ' ')
        ++buffer;
    if (*buffer == '\0')
        return buffer;
    while (*buffer == ' ')
        ++buffer;
    return buffer;
}

void loop(client_server_t *server, char *buffer)
{
    for (int i = 0; i < COMMANDS_NB; i++)
        if (!strncasecmp(commands[i], buffer, strlen(commands[i])))
            fptr_commands[i](server, buffer);
}

void handle_commands(client_server_t *server)
{
    char *buffer = NULL;
    size_t size = 0;

    while (server->logged && getline(&buffer, &size, stdin) != -1) {
        dprintf(server->sock_fd, buffer);
        buffer[strlen(buffer) - 1] = '\0';
        loop(server, buffer);
    }
    free(buffer);
}
