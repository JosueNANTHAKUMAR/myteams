##
## EPITECH PROJECT, 2022
## minishell1
## File description:
## Makefile for minishell1
##

SRC	=	sources/main.c \
		sources/handle_commands.c \
		sources/log_command.c \
		sources/message.c \
		sources/sub.c \
		sources/sub_result.c \
		sources/create.c \
		sources/use.c \
		sources/help.c

NAME	=	myteams_cli

OBJ	=	$(SRC:.c=.o)

CFLAGS	=	-Wall -Wextra

CPPFLAGS	=	-I../lib/my/ -I./includes/ -ldl -luuid \
				-I../libs/myteams/ -L../libs/myteams/ -lmyteams

TESTS =		tests/

TEST_OBJ = $(TESTS:.c=.o)

LIB_TEST = libutest.a

TEST_NAME = unit_tests

TEST_INCLUDE = -lcriterion --coverage

all: build

build: $(OBJ)
	make -C ../lib/my/
	$(CC) -o $(NAME) $(OBJ) $(CPPFLAGS) ../lib/libmy.a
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
	rm -rf tests/*.o

fclean:	clean
	make fclean -C ../lib/my/
	rm -rf ../$(NAME)
	rm -rf $(TEST_NAME)

re:	fclean all

.PHONY:	all build debug clean fclean re
