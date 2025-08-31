SERVER_NAME = server
SERVER_BONUS_NAME = server_bonus

CLIENT_NAME = client
CLIENT_BONUS_NAME = client_bonus

SERVER_SRCS = server.c
SERVER_BONUS_SRCS = server_bonus.c

CLIENT_SRCS = client.c
CLIENT_BONUS_SRCS = client_bonus.c

SERVER_OBJS = $(SERVER_SRCS:.c=.o)
SERVER_BONUS_OBJS = $(SERVER_BONUS_SRCS:.c=.o)

CLIENT_OBJS = $(CLIENT_SRCS:.c=.o)
CLIENT_BONUS_OBJS = $(CLIENT_BONUS_SRCS:.c=.o)

LIB_DIR = libft

PRINTF_DIR = ft_printf

LIB = $(LIB_DIR)/libft.a

PRINTF = $(PRINTF_DIR)/libftprintf.a

CC = cc

CFLAGS = -Wall -Werror -Wextra

all: $(LIB) $(PRINTF) $(SERVER_NAME) $(CLIENT_NAME)

$(LIB):
	make -C $(LIB_DIR)

$(PRINTF):
	make -C $(PRINTF_DIR)

$(SERVER_NAME): $(SERVER_OBJS) $(LIB) $(PRINTF)
	$(CC) $(CFLAGS) $(SERVER_OBJS) -L$(LIB_DIR) -lft -L$(PRINTF_DIR) -lftprintf -o $(SERVER_NAME)

$(CLIENT_NAME): $(CLIENT_OBJS) $(LIB) $(PRINTF)
	$(CC) $(CFLAGS) $(CLIENT_OBJS) -L$(LIB_DIR) -lft -L$(PRINTF_DIR) -lftprintf -o $(CLIENT_NAME)

%.o: %.c
	$(CC) $(CFLAGS) -I$(LIB_DIR) -I$(PRINTF_DIR) -c $< -o $@

bonus: $(SERVER_BONUS_NAME) $(CLIENT_BONUS_NAME)

$(SERVER_BONUS_NAME): $(SERVER_BONUS_OBJS) $(LIB) $(PRINTF)
	$(CC) $(CFLAGS) $(SERVER_BONUS_OBJS) -L$(LIB_DIR) -lft -L$(PRINTF_DIR) -lftprintf -o $(SERVER_BONUS_NAME)

$(CLIENT_BONUS_NAME): $(CLIENT_BONUS_OBJS) $(LIB) $(PRINTF)
	$(CC) $(CFLAGS) $(CLIENT_BONUS_OBJS) -L$(LIB_DIR) -lft -L$(PRINTF_DIR) -lftprintf -o $(CLIENT_BONUS_NAME)

clean:
	rm -f $(SERVER_OBJS) $(CLIENT_OBJS) $(SERVER_BONUS_OBJS) $(CLIENT_BONUS_OBJS)
	make -C $(LIB_DIR) clean
	make -C $(PRINTF_DIR) clean

fclean: clean
	rm -f $(SERVER_NAME) $(CLIENT_NAME) $(SERVER_BONUS_NAME) $(CLIENT_BONUS_NAME)

re: fclean all

.PHONY: all clean fclean re bonus