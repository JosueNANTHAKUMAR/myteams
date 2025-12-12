/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** commands
*/

#ifndef COMMANDS_H_
    #define COMMANDS_H_
    #define COMMANDS_NB 11
    #include "server.h"

static const char *commands[] = {"/login", "/logout", "/users", "/user",
    "/create", "/use", "/list", "/subscribed", "/subscribe", "/messages",
    "/send"};

void log_user(server_t *server, char *line, client_t *client);
void logout_user(server_t *server, char *line, client_t *client);
void user_list(server_t *server, char *line, client_t *client);
void user_details(server_t *server, char *line, client_t *client);
void create_command(server_t *server, char *line, client_t *client);
void use_commands(server_t *server, char *line, client_t *client);
void list_command(server_t *server, __attribute__((unused))
char *line, client_t *client);
void subcribed_command(server_t *server, char *line, client_t *client);
void subscribe_command(server_t *server, char *line, client_t *client);
void messages_command(server_t *server, char *line, client_t *client);
void send_command(server_t *server, char *line, client_t *client);

static void (*fptr_commands[])(server_t *, char *, client_t *) =
    {&log_user, &logout_user, &user_list, &user_details, &create_command,
    &use_commands, &list_command, &subcribed_command, &subscribe_command,
    &messages_command, &send_command};

#endif /* !COMMANDS_H_ */
