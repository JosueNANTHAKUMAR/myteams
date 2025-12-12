/*
** EPITECH PROJECT, 2022
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** message.c
*/

#include "client_server.h"
#include "logging_client.h"
#include <unistd.h>
#include <string.h>
#include <uuid/uuid.h>
#include <dlfcn.h>
#include <stdio.h>

void send_message_to_user(client_server_t *server, char *line)
{
    char *args = remove_command(line);
    char *user_uuid = strtok(args, " ");
    char *message_body = strtok(NULL, "");
    int send_status = 0;
    if (!server->logged || !user_uuid || !message_body) {
        printf("Usage: /send <user_uuid> <message_body>\n");
        return;
    }
    if (write(server->sock_fd, line, strlen(line) + 1) == -1)
        exit_programme(server, 84, "write failed for /send command");
    if (read(server->sock_fd, &send_status, sizeof(int)) > 0) {
        if (send_status)
            printf("Message sent to user UUID %s.\n", user_uuid);
        else
            printf("Failed to send message to user UUID %s.\n",
            user_uuid);
    } else {
        printf("Failed to get send status for message to user UUID %s."
            "\n", user_uuid);
    }
}
