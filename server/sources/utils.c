/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myftp-marouan.bader
** File description:
** utils
*/

#include "my.h"
#include "server.h"
#include <stdlib.h>
#include <stdio.h>
#include <dlfcn.h>
#include <unistd.h>

void exit_programme(server_t *server, int ret_value, char *message)
{
    client_t *client_it;

    if (server != NULL) {
        SLIST_FOREACH(client_it, &server->clients, next)
            close(client_it->sock_fd);
        SLIST_INIT(&server->users);
        SLIST_INIT(&server->teams);
        SLIST_INIT(&server->clients);
        close(server->sock_fd);
    }
    printf("%s\n", message);
    exit(ret_value);
}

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

char *convert_addr(char *buffer)
{
    char **board = my_str_to_word_array(buffer, ',');
    char *tmp = NULL;

    if (board[3] != NULL)
        asprintf(&tmp, "%s.%s.%s.%s", board[0], board[1], board[2], board[3]);
    return tmp;
}

int convert_port(char *buffer)
{
    char **board = my_str_to_word_array(buffer, ',');

    if (board[4] != NULL && board[5] != NULL)
        return atoi(board[4]) * 256 + atoi(board[5]);
    return 0;
}
