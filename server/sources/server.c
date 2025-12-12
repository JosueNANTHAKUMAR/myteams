/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myftp-marouan.bader
** File description:
** server
*/

#include "server.h"
#include <stdio.h>
#include <sys/select.h>
#include <sys/signalfd.h>
#include <signal.h>
#include <time.h>

static void set_fds(server_t *server)
{
    client_t *it = NULL;

    FD_ZERO(&server->rfds);
    FD_SET(server->sig_fd, &server->rfds);
    FD_SET(server->sock_fd, &server->rfds);
    SLIST_FOREACH(it, &server->clients, next)
        FD_SET(it->sock_fd, &server->rfds);
}

static void block_server_signals(server_t *server)
{
    sigset_t mask;
    int sfd = 0;

    sigemptyset(&mask);
    sigaddset(&mask, SIGINT);
    sigaddset(&mask, SIGQUIT);
    if (sigprocmask(SIG_BLOCK, &mask, NULL) == -1)
        exit_programme(server, 84, "sigprocmask failed");
    if ((sfd = signalfd(-1, &mask, 0)) == -1)
        exit_programme(server, 84, "signalfd failed");
    server->sig_fd = sfd;
}

void server_loop(server_t *server)
{
    block_server_signals(server);
    while (server->online) {
        set_fds(server);
        handle_client(server);
    }
}
