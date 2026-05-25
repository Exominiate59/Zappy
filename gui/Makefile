##
## EPITECH PROJECT, 2024
## Zappy GUI
## File description:
## Makefile — SFML 3.x (Homebrew)
##

NAME	= zappy_gui

CXX		= g++
CXXFLAGS = -Wall -Wextra -Werror -std=c++17 \
		   -I./include \
		   -I/opt/homebrew/include

LDFLAGS	= -L/opt/homebrew/lib \
		  -lsfml-graphics -lsfml-window -lsfml-system -lsfml-network

SRC		=

OBJ		= $(SRC:.cpp=.o)

all:
	@echo "GUI: nothing to build yet"

clean:

fclean: clean
	$(RM) zappy_gui

re: fclean all

.PHONY: all clean fclean re
