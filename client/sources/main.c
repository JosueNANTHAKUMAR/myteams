/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myftp-marouan.bader
** File description:
** client
*/

#include "client_server.h"
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

void exit_programme(client_server_t *server, int ret_value, char *message)
{
    close(server->sock_fd);
    printf("%s\n", message);
    exit(ret_value);
}

void init_client_server(client_server_t *server, char **argv)
{
    struct in_addr addr;
    struct sockaddr_in client = {
    .sin_family = AF_INET,
    .sin_port = htons(atoi(argv[2])),
    .sin_addr.s_addr = INADDR_ANY
    };
    socklen_t len = sizeof(client);

    if (inet_pton(AF_INET, argv[1], &addr) != 1)
        exit_programme(server, 84, "inet_pton failed");
    client.sin_addr = addr;
    server->sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    server->logged = true;
    if (connect(server->sock_fd, (struct sockaddr *) &client, len) == -1)
        exit_programme(server, 84, "couldn't connect");
}

int help(char *argv)
{
    if (!argv || strcmp(argv, "-help") != 0) {
        return 84;
    }
    printf("USAGE: ./myteams_cli ip port\n");
    printf("\tip is the server ip address on which the server socket listen\n");
    printf("\tport is the port number on which the server socket listens\n");
    return 0;
}

int main(int argc, char **argv)
{
    client_server_t server;

    if (argc != 3)
        return help(argv[1]);
    init_client_server(&server, argv);
    handle_commands(&server);
    return 0;
}
