/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myftp-marouan.bader
** File description:
** main
*/

#include <string.h>
#include "server.h"
#include <time.h>
#include <sys/select.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>
#include <dlfcn.h>
#include <stdio.h>

static void init_server(server_t *server, char **argv)
{
    server->sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    SLIST_INIT(&server->clients);
    SLIST_INIT(&server->users);
    SLIST_INIT(&server->teams);
    SLIST_INIT(&server->discussions);
    struct sockaddr_in addr = {
        .sin_family = AF_INET,
        .sin_port = htons(atoi(argv[1])),
        .sin_addr.s_addr = INADDR_ANY};
    server->max_fd = server->sock_fd + 1;
    FD_ZERO(&server->rfds);
    FD_SET(server->sock_fd, &server->rfds);
    if (bind(server->sock_fd, (struct sockaddr *)&addr, sizeof(addr)) == -1)
        exit_programme(server, 84, "bind failed");
    listen(server->sock_fd, FD_SETSIZE);
    srand(time(NULL));
    load_users(server);
    server->context.context = NONE;
    server->online = true;
}

void save_datas(server_t *server)
{
    save_private_msgs(server);
    save_discussions(server);
    save_replys(server);
    save_threads(server);
    save_channels(server);
    save_teams(server);
    save_users(server);
}

int help(char *argv)
{
    if (strcmp(argv, "-help") != 0) {
        return 0;
    }
    printf("USAGE: ./myteams_server port\n\n");
    printf("\tport is the port number on which the server socket listens.\n");
    return 1;
}

int main(int argc, char **argv)
{
    server_t server;

    if (argc != 2)
        return 84;
    if (help(argv[1]))
        return 0;
    init_server(&server, argv);
    server_loop(&server);
    save_datas(&server);
    close(server.sock_fd);
    return 0;
}
