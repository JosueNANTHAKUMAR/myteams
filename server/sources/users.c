/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** clients
*/

#include "server.h"
#include "logging_server.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>


user_t *create_user(char *name, server_t *server)
{
    user_t *user = malloc(sizeof(user_t));
    char uuid_str[UUID_STR_LEN] = {0};

    if (user == NULL)
        exit_programme(server, 84, "malloc failed while creating user");
    user->logged = true;
    user->nb_teams = 0;
    user->next.sle_next = NULL;
    strcpy(user->username, name);
    uuid_generate(user->uuid);
    uuid_unparse(user->uuid, uuid_str);
    server_event_user_created(uuid_str, user->username);
    return user;
}

void load_users(server_t *server)
{
    int fd = open("saves/users.data", O_RDONLY);
    user_t *user = malloc(sizeof(user_t));
    int bytes = 0;
    char uuid_str[37] = {0};

    if (fd == -1)
        exit_programme(server, 84, "open users data failed while reading");
    while (1) {
        bytes = read(fd, user, sizeof(user_t));
        if (bytes == 0 || bytes == -1)
            break;
        uuid_unparse(user->uuid, uuid_str);
        user->next.sle_next = NULL;
        SLIST_INSERT_HEAD(&server->users, user, next);
        server_event_user_loaded(uuid_str, user->username);
        user = malloc(sizeof(user_t));
    }
    free(user);
    close(fd);
}

void save_users(server_t *server)
{
    int fd = open("saves/users.data", O_WRONLY | O_TRUNC | O_CREAT);
    user_t *user_it = NULL;

    if (fd == -1)
        exit_programme(server, 84, "open users data failed while saving");
    SLIST_FOREACH(user_it, &server->users, next) {
        write(fd, user_it, sizeof(user_t));
    }
    SLIST_INIT(&server->users);
    close(fd);
}
