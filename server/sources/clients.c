/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myftp-marouan.bader
** File description:
** clients
*/

#include <string.h>
#include <sys/select.h>
#include <sys/signalfd.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include "server.h"

static client_t *create_client(int fd)
{
    client_t *client = malloc(sizeof(client_t));

    client->sock_fd = fd;
    client->user = NULL;
    client->next.sle_next = NULL;
    return client;
}

client_t *is_in_list(fd_set *rfds, server_t *server)
{
    client_t *it = NULL;

    SLIST_FOREACH(it, &server->clients, next)
        if (FD_ISSET(it->sock_fd, rfds))
            return it;
    return NULL;
}

void handle_client(server_t *server)
{
    int client_sock = 0;
    struct sockaddr_in client_addr;
    socklen_t len = sizeof(client_addr);
    client_t *client = NULL;
    int retval = select(server->max_fd, &server->rfds, NULL, NULL, NULL);

    if (FD_ISSET(server->sig_fd, &server->rfds))
        server->online = false;
    if (retval == -1)
        perror("select()");
    if (retval >= 0 && FD_ISSET(server->sock_fd, &server->rfds)) {
        client_sock = accept(server->sock_fd, (struct sockaddr *)&client_addr,
        &len);
        if (client_sock >= server->max_fd)
            server->max_fd = client_sock + 1;
        FD_SET(client_sock, &server->rfds);
        SLIST_INSERT_HEAD(&server->clients, create_client(client_sock), next);
    } else if (retval >= 0 &&
    (client = is_in_list(&server->rfds, server)) != NULL)
        interpret_commands(server, client);
}
