NAME    = codexion
CC      = cc
CFLAGS  = -Wall -Wextra -Werror -pthread
RM      = rm -f

CFILES  = main.c parser.c utils.c heap.c heap_utils.c state.c dongle.c dongle_utils.c coder.c coder_utils.c sim.c monitor.c
OFILES  = $(CFILES:.c=.o)
HEADER  = codexion.h

all: $(NAME)

$(OFILES): $(HEADER)

$(NAME): $(OFILES)
	$(CC) $(CFLAGS) $(OFILES) -o $(NAME)

clean:
	$(RM) $(OFILES)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
.SECONDARY: $(OFILES)
