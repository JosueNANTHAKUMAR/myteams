/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** interpret_commands
*/

#include "commands.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

void interpret_commands(server_t *server, client_t *client)
{
    char *buffer = NULL;
    size_t size = 0;
    FILE *file = fdopen(client->sock_fd, "r");

    if (getline(&buffer, &size, file) == -1)
        return;
    buffer[strlen(buffer) - 1] = '\0';
    for (int i = 0; i < COMMANDS_NB; i++)
        if (!strncasecmp(commands[i], buffer, strlen(commands[i])))
            fptr_commands[i](server, buffer, client);
    free(buffer);
}
