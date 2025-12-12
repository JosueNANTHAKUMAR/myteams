##
## EPITECH PROJECT, 2023
## B-NWP-400-PAR-4-1-myteams-marouan.bader
## File description:
## Makefile
##

all:	server client

server:
	make -C server/

client:
	make -C client/

debug:
	make debug -C server/
	make debug -C client/

clean:
	make clean -C server/
	make clean -C client/

fclean:	clean
	make fclean -C server/
	make fclean -C client/

re:	fclean all

.PHONY:	all server client debug clean fclean re
