/*
** EPITECH PROJECT, 2023
** B-NWP-400-PAR-4-1-myteams-marouan.bader
** File description:
** channels
*/

#ifndef CHANNELS_H_
    #define CHANNELS_H_

    #include "team.h"
    #include "threads.h"

typedef struct channel_s {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    SLIST_HEAD(threads_list, thread_s) threads;
    SLIST_ENTRY(channel_s) next;
    uuid_t team_uuid;
    uuid_t uuid;
} __attribute__((packed)) channel_t;

channel_t *find_channel_from_uuid(server_t *server, uuid_t team_uuid,
uuid_t channel_uuid);
channel_t *create_channel(char *description, char *name, team_t *team,
server_t *server);

#endif /* !CHANNELS_H_ */
