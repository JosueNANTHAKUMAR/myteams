/*
** EPITECH PROJECT, 2023
** teams
** File description:
** help
*/

#include "client_server.h"
#include "logging_client.h"
#include <unistd.h>
#include <string.h>
#include <uuid/uuid.h>
#include <dlfcn.h>
#include <stdio.h>

void help_command(client_server_t *server, char *line)
{
    if (write(server->sock_fd, line, strlen(line) + 1) == -1)
        exit_programme(server, 84, "write failed for /users command");
    printf("All commands:\n");
    printf("    /help : /login [“user_name”] : /logout\n\
    /users : /user [“user_uuid”] : /send [“user_uuid”] [“message_body”] : /messages [“user_uuid”]\n\
    /subscribe [“team_uuid”] : /subscribed ?[“team_uuid”] : /unsubscribe [“team_uuid”]\n\
    /use ?[“team_uuid”] ?[“channel_uuid”] ?[“thread_uuid”]\n\
    /create : /list : /info\n");
    return;
}
