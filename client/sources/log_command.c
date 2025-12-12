/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** log_command
*/

#include "client_server.h"
#include "logging_client.h"
#include <unistd.h>
#include <string.h>
#include <uuid/uuid.h>
#include <dlfcn.h>
#include <stdio.h>

void log_user(client_server_t *server, char *line)
{
    char *username = remove_command(line);
    uuid_t uuid;
    char uuid_str[UUID_STR_LEN] = {0};

    if (read(server->sock_fd, &uuid, sizeof(uuid_t)) == -1)
        exit_programme(server, 84, "read user uuid failed for log");
    uuid_unparse(uuid, uuid_str);
    client_event_logged_in(uuid_str, username);
}

void logout_user(client_server_t *server, char *line)
{
    char *username = remove_command(line);
    char uuid_str[UUID_STR_LEN] = {0};

    if (write(server->sock_fd, line, strlen(line)) == -1)
        exit_programme(server, 84, "write logout command failed");
    if (read(server->sock_fd, &uuid_str, UUID_STR_LEN) == -1)
        exit_programme(server, 84, "read user uuid failed for logout");
    server->logged = false;
    client_event_logged_out(uuid_str, username);
}

void get_users(client_server_t *server, char *line)
{
    if (server->logged == false) {
        printf("You must be logged in to use this command.\n");
        return;
    }
    if (write(server->sock_fd, line, strlen(line) + 1) == -1)
        exit_programme(server, 84, "write failed for /users command");
    char user_id[UUID_STR_LEN] = {0};
    char user_name[UUID_STR_LEN] = {0};
    int user_status = 0;
    while (read(server->sock_fd, user_id, UUID_STR_LEN - 1) > 0 &&
        read(server->sock_fd, user_name, UUID_STR_LEN - 1) > 0 &&
        read(server->sock_fd, &user_status, sizeof(int)) > 0) {
        client_print_users(user_id, user_name, user_status);
        memset(user_id, 0, UUID_STR_LEN);
        memset(user_name, 0, UUID_STR_LEN);
        user_status = 0;
    }
}

void get_user_details(client_server_t *server, char *line)
{
    if (server->logged == false) {
        printf("You must be logged in to use this command.\n");
        return;
    }
    char *user_uuid = remove_command(line);
    if (write(server->sock_fd, line, strlen(line) + 1) == -1)
        exit_programme(server, 84, "write failed for /user command");
    char user_id[UUID_STR_LEN] = {0};
    char user_name[UUID_STR_LEN] = {0};
    int user_status = 0;
    if (read(server->sock_fd, user_id, UUID_STR_LEN - 1) > 0 &&
        read(server->sock_fd, user_name, UUID_STR_LEN - 1) > 0 &&
        read(server->sock_fd, &user_status, sizeof(int)) > 0)
        client_print_user(user_id, user_name, user_status);
    else
        printf("Failed to get user details for UUID %s.\n", user_uuid);
}
