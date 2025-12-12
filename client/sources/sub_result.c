/*
** EPITECH PROJECT, 2023
** teams
** File description:
** sub_result
*/

#include "client_server.h"
#include "logging_client.h"
#include <uuid/uuid.h>
#include <stdlib.h>
#include <unistd.h>

void team_user(int fd)
{
    char user_uuid[UUID_STR_LEN] = {0};
    char user_name[MAX_NAME_LENGTH] = {0};
    char user_status[1] = {0};

    while (read(fd, &user_uuid, UUID_STR_LEN) != -1) {
        read(fd, &user_name, MAX_NAME_LENGTH);
        read(fd, &user_status, 1);
        client_print_users(user_uuid, user_name, atoi(user_status));
    }
}

void subs_team(int fd)
{
    char team_uuid[UUID_STR_LEN] = {0};
    char team_name[MAX_NAME_LENGTH] = {0};
    char team_description[MAX_DESCRIPTION_LENGTH] = {0};

    while (read(fd, &team_uuid, UUID_STR_LEN) != -1) {
        read(fd, &team_name, MAX_NAME_LENGTH);
        read(fd, &team_description, MAX_DESCRIPTION_LENGTH);
        client_print_teams(team_uuid, team_name, team_description);
    }
}
