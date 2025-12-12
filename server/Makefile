##
## EPITECH PROJECT, 2022
## minishell1
## File description:
## Makefile for minishell1
##

SRC	=	sources/main.c \
		sources/clients.c \
		sources/server.c \
		sources/utils.c \
		sources/users.c \
		sources/teams.c \
		sources/channel.c \
		sources/threads.c \
		sources/reply.c \
		sources/discussion.c \
		sources/private_msg.c \
		sources/commands/interpret_commands.c \
		sources/commands/log_commands.c \
		sources/commands/user_list_command.c \
		sources/commands/user_details.c \
		sources/commands/use_commands.c \
		sources/commands/create_commands.c \
		sources/commands/list_commands.c \
		sources/commands/messages_command.c \
		sources/commands/subscribe_commands.c \
		sources/commands/send_command.c

NAME	=	myteams_server

OBJ	=	$(SRC:.c=.o)

CFLAGS	=	-Wall -Wextra

CPPFLAGS	=	-I../lib/my/ -I./includes/ -ldl -L -lmy -luuid\
				-I../libs/myteams/

LDLIBS	=	-lmyteams
LDFLAGS	=	-L../libs/myteams

TESTS =		tests/

TEST_OBJ = $(TESTS:.c=.o)

LIB_TEST = libutest.a

TEST_NAME = unit_tests

TEST_INCLUDE = -lcriterion --coverage

all: build

build: $(OBJ)
	make -C ../lib/my/
	$(CC) $(LDLIBS) -o $(NAME) $(OBJ) $(CPPFLAGS) $(LDFLAGS) ../lib/libmy.a
	mv $(NAME) ../

debug:	CFLAGS += -g3
debug:	build

unit_tests: fclean
		$(MAKE) -C ./lib/my
		$(CC) $(TESTS) ../lib/libmy.a $(TEST_INCLUDE) $(CFLAGS) -o $(TEST_NAME)

tests_run: unit_tests
			./$(TEST_NAME)
			gcovr

clean:
	make clean -C ../lib/my/
	rm -rf sources/*.o
	rm -rf sources/*~
	rm -rf sources/commands/*.o
	rm -rf sources/commands/*~
	rm -rf tests/*.o

fclean:	clean
	make fclean -C ../lib/my/
	rm -rf ../$(NAME)
	rm -rf $(TEST_NAME)

re:	fclean all

.PHONY:	all build debug clean fclean re
