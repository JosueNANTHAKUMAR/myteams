/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** reply
*/

#ifndef REPLY_H_
    #define REPLY_H_
    #include "thread.h"

typedef struct reply_s {
    char message[MAX_BODY_LENGTH];
    user_t *user;
    uuid_t thread_uuid;
    uuid_t channel_uuid;
    uuid_t team_uuid;
    SLIST_ENTRY(reply_s) next;
} __attribute__((packed)) reply_t;

reply_t *create_reply(server_t *server, char *body, user_t *user,
thread_t *thread);
void load_replys(server_t *server);
void save_replys(server_t *server);

#endif /* !REPLY_H_ */
