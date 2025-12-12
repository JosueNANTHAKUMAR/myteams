/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** clients
*/

#ifndef CLIENTS_H_
    #define CLIENTS_H_

    #define MAX_NAME_LENGTH 32
    #define MAX_DESCRIPTION_LENGTH 255
    #define MAX_BODY_LENGTH 512
    #define MAX_USERS 100
    #define MAX_TEAMS 100
    #include <stdbool.h>
    #include <netinet/in.h>
    #include <sys/queue.h>
    #include <uuid/uuid.h>

typedef struct user_s {
    char username[MAX_NAME_LENGTH];
    bool logged;
    SLIST_ENTRY(user_s) next;
    uuid_t teams[MAX_TEAMS];
    int nb_teams;
    uuid_t uuid;
} __attribute__((packed)) user_t;

typedef struct client_s {
    user_t *user;
    int sock_fd;
    SLIST_ENTRY(client_s) next;
} client_t;

#endif /* !CLIENTS_H_ */
