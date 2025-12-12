/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** teams
*/

#ifndef TEAMS_H_
    #define TEAMS_H_

    #include "server.h"

typedef struct team_s {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    server_t *server;
    SLIST_ENTRY(team_s) next;
    SLIST_HEAD(channels_list, channel_s) channels;
    uuid_t users[MAX_USERS];
    uuid_t uuid;
    int nb_users;
} __attribute__((packed)) team_t;

team_t *create_team(char *description, char *name, server_t *server,
user_t *user);
void load_teams(server_t *server);
void save_teams(server_t *server);
team_t *find_team_from_uuid(server_t *server, uuid_t uuid);
void subscribe_user(client_t *client, team_t *team);

#endif /* !TEAMS_H_ */
