# ══════════════════════════════════════════════════════════════════════════════ #
#                                  CODEXION                                      #
# ══════════════════════════════════════════════════════════════════════════════ #

NAME	= codexion
CC		= gcc
CFLAGS	= -Wall -Wextra -Werror -pthread -g

# ══════════════════════════════════════════════════════════════════════════════ #
#                                  SOURCES                                      #
# ══════════════════════════════════════════════════════════════════════════════ #

SRCS	= main.c \
		  parse.c \
		  log.c \
		  stack.c \
		  sim_utils.c \
		  sim_utils_1.c \
		  sim_round.c \
		  sim.c 

OBJS	= $(SRCS:.c=.o)

# ══════════════════════════════════════════════════════════════════════════════ #
#                                   RULES                                       #
# ══════════════════════════════════════════════════════════════════════════════ #

all: header $(NAME) footer



$(NAME): $(OBJS)
	@echo "Linking   → $(NAME)"
	@$(CC) $(CFLAGS) $(OBJS) -o $(NAME)
	@echo "✓ Binary  →  $(NAME) ready"

%.o: %.c codexion.h
	@echo "Compiling →  $<"
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@echo ""
	@echo "--------------------------------"
	@echo ""
	@echo "Cleaning object files...\n"
	@rm -f $(OBJS)
	@echo "✓ Objects removed"

fclean: clean
	@echo ""
	@echo "--------------------------------"
	@echo ""
	@echo "Removing binary..."
	@rm -f $(NAME)
	@echo " ✓ $(NAME) removed"
	@echo ""
	@echo "--------------------------------"
	@echo ""


re: fclean all

# ══════════════════════════════════════════════════════════════════════════════ #
#                                  HELPERS                                      #
# ══════════════════════════════════════════════════════════════════════════════ #

header:
	@echo ""
	@echo "  ╔══════════════════════════════╗"
	@echo "  ║  CODEXION   -   building...  ║"
	@echo "  ╚══════════════════════════════╝"
	@echo ""

footer:
	@echo ""
	@echo "  ╔══════════════════════════════╗"
	@echo "  ║  ✓  Build complete !         ║"
	@echo "  ╚══════════════════════════════╝"
	@echo ""

.PHONY: all clean fclean re header footer