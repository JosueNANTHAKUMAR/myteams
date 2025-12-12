/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** private_msg
*/

#ifndef PRIVATE_MSG_H_
    #define PRIVATE_MSG_H_
    #include "server.h"
    #define CREATOR 0
    #define RECEIVER 1

typedef struct private_msg_s {
    uuid_t users_uuid[2];
    user_t *user;
    char message[MAX_BODY_LENGTH];
    SLIST_ENTRY(private_msg_s) next;
} __attribute__((packed)) private_msg_t;

typedef struct discussion_s {
    uuid_t users_uuid[2];
    SLIST_HEAD(private_messages_list, private_msg_s) private_messages;
    SLIST_ENTRY(discussion_s) next;
} __attribute__((packed)) discussion_t;

private_msg_t *create_private_msg(server_t *server, char *body, user_t *sender,
user_t *receiver);
discussion_t *find_discussion_from_uuids(server_t *server, uuid_t user,
uuid_t other);
discussion_t *create_discussion(server_t *server, char *body, user_t *sender,
user_t *receiver);

#endif /* !PRIVATE_MSG_H_ */
