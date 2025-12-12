/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** teams
*/

#include "team.h"
#include "logging_server.h"
#include <fcntl.h>
#include <dlfcn.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

team_t *find_team_from_uuid(server_t *server, uuid_t uuid)
{
    team_t *team_it = NULL;

    SLIST_FOREACH(team_it, &server->teams, next);
        if (!uuid_compare(team_it->uuid, uuid))
            return team_it;
    return NULL;
}

team_t *create_team(char *description, char *name, server_t *server,
user_t *user)
{
    team_t *team = malloc(sizeof(team_t));
    char uuid_str[37];

    if (team == NULL)
        exit_programme(server, 84, "malloc failed while creating a team");
    team->server = server;
    team->nb_users = 1;
    team->next.sle_next = NULL;
    strcpy(team->description, description);
    strcpy(team->name, name);
    SLIST_INIT(&team->channels);
    uuid_copy(team->users[team->nb_users - 1], user->uuid);
    team->nb_users = 0;
    uuid_generate(team->uuid);
    uuid_unparse(team->uuid, uuid_str);
    uuid_copy(user->teams[user->nb_teams], team->uuid);
    server_event_team_created(uuid_str, team->name, user->username);
    return team;
}

void load_teams(server_t *server)
{
    int fd = open("saves/teams.data", O_RDONLY);
    team_t *team = malloc(sizeof(team_t));
    int bytes = 0;

    if (fd == -1)
        exit_programme(server, 84, "open teams data failed while reading");
    while (1) {
        bytes = read(fd, team, sizeof(team_t));
        if (bytes == 0 || bytes == -1)
            break;
        team->server = server;
        SLIST_INSERT_HEAD(&server->teams, team, next);
        team = malloc(sizeof(team_t));
    }
    free(team);
    close(fd);
}

void save_teams(server_t *server)
{
    int fd = open("saves/teams.data", O_WRONLY | O_TRUNC | O_CREAT);
    team_t *team_it = NULL;

    if (fd == -1)
        exit_programme(server, 84, "open teams data failed while saving");
    SLIST_FOREACH(team_it, &server->teams, next)
        write(fd, team_it, sizeof(team_t));
    SLIST_INIT(&server->teams);
    close(fd);
}
