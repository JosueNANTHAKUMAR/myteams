/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** server
*/

#ifndef SERVER_H_
    #define SERVER_H_
    #define _GNU_SOURCE
    #include "clients.h"
    #include <sys/socket.h>
    #include <sys/types.h>
    #include <netinet/in.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include "logging_server.h"

enum CONTEXT {
    TEAM,
    CHANNEL,
    THREAD,
    NONE
};

typedef struct context_s {
    int context;
    uuid_t team_uuid;
    uuid_t channel_uuid;
    uuid_t thread_uuid;
} context_t;

typedef struct server_s {
    int sock_fd;
    int sig_fd;
    int max_fd;
    fd_set rfds;
    context_t context;
    bool online;
    SLIST_HEAD(clients_list, client_s) clients;
    SLIST_HEAD(teams_list, team_s) teams;
    SLIST_HEAD(server_users_list, user_s) users;
    SLIST_HEAD(discussions_list, discussion_s) discussions;
} server_t;

void exit_programme(server_t *server, int ret_value, char *message);
void server_loop(server_t *server);
void handle_client(server_t *server);
user_t *create_user(char *name, server_t *server);
void load_users(server_t *server);
void save_users(server_t *server);
void save_channels(server_t *server);
void save_teams(server_t *server);
void save_treads(server_t *server);
void save_replys(server_t *server);
void save_discussions(server_t *server);
void save_private_msgs(server_t *server);
void save_threads(server_t *server);
char *remove_command(char *buffer);
void interpret_commands(server_t *server, client_t *client);

#endif /* !SERVER_H_ */
