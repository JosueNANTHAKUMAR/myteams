/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** threads
*/

#ifndef THREADS_H_
    #define THREADS_H_

    #include "channel.h"

typedef struct thread_s {
    char title[MAX_NAME_LENGTH];
    char body[MAX_BODY_LENGTH];
    SLIST_ENTRY(thread_s) next;
    SLIST_HEAD(replys_list, reply_s) replys;
    uuid_t channel_uuid;
    uuid_t team_uuid;
    uuid_t uuid;
} __attribute__((packed)) thread_t;

thread_t *find_thread_from_uuid(server_t *server, uuid_t team_uuid,
uuid_t channel_uuid, uuid_t thread_uuid);
thread_t *create_thread(char *body, char *title, user_t *user,
channel_t *channel);

#endif /* !THREADS_H_ */
