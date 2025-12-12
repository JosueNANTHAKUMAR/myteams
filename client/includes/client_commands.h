/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** commands
*/

#ifndef CLIENT_COMMANDS_H_
    #define CLIENT_COMMANDS_H_
    #define COMMANDS_NB 10
    #include "client_server.h"

static const char *commands[] = {"/help", "/login", "/logout", "/users", "/user",
    "/send", "/messages", "/subscribe", "/subscribed", "/use"};

void log_user(client_server_t *server, char *line);
void logout_user(client_server_t *server, char *line);
void get_users(client_server_t *server, char *line);
void get_user_details(client_server_t *server, char *line);
void send_message_to_user(client_server_t *server, char *line);
void subscribe(client_server_t *server, char *line);
void subscribed(client_server_t *server, char *line);
void use(client_server_t *server, char *line);
void help_command(client_server_t *server, char *line);

static void (*fptr_commands[])(client_server_t *, char *) =
    {&help_command, &log_user, &logout_user, &get_users, &get_user_details,
    &send_message_to_user, &subscribe, &subscribed, &use};

#endif /* !COMMANDS_H_ */
