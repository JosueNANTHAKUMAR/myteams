/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** client_server
*/

#ifndef CLIENT_SERVER_H_
    #define CLIENT_SERVER_H_
    #define MAX_NAME_LENGTH 32
    #define MAX_DESCRIPTION_LENGTH 255
    #define MAX_BODY_LENGTH 512
    #include <sys/socket.h>
    #include <sys/types.h>
    #include <netinet/in.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <stdbool.h>

typedef struct client_server_s {
    int sock_fd;
    bool logged;
} client_server_t;

void handle_commands(client_server_t *server);
void exit_programme(client_server_t *server, int ret_value, char *message);
char *remove_command(char *buffer);

#endif /* !CLIENT_SERVER_H_ */
