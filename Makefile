NAME = fdf

SRC_DIR = src
INC_DIR = include
LIBFT_DIR = libft

## MLX
MLX_DIR = minilibx-linux
LIB_MLX = $(MLX_DIR)/libmlx_Linux.a
1X_FLAGS = -lXext -lX11 -lm -lz

SRC = $(wildcard $(SRC_DIR)/*.c)

OBJ = $(SRC:$(SRC_DIR)/%.c=$(SRC_DIR)/%.o)

CC = cc
CFLAGS = -Wall -Wextra -Werror
IFLAGS = -I$(INC_DIR) -I$(LIBFT_DIR)/$(INC_DIR) -I$(MLX_DIR)
LFLAGS = -l$(LIBFT_DIR)/libft.a
LIBFT = $(LIBFT_DIR)/libft.a
AR = ar
ARFLAGS = rcs

all: $(NAME)

$(NAME): $(OBJ) $(LIBFT)
	@echo "Creating $(NAME)..."
	@$(CC) $(CFLAGS) $(IFLAGS) $(OBJ) $(LIBFT) $(LIB_MLX) $(1X_FLAGS) -o $(NAME) 
	@echo "Created $(NAME)"

$(LIBFT):
	@make -C $(LIBFT_DIR) all

# bonus: IFLAGS += -I$(BONUS_DIR)
# bonus: $(BONUS_NAME)

# $(BONUS_NAME): $(BOBJ) $(POBJ) $(LIBFT)
# 	@echo "Creating bonus $(BONUS_NAME)..."
# 	@$(CC) $(CFLAGS) $(IFLAGS) $(POBJ) $(BOBJ) $(LIBFT) -o $(BONUS_NAME) 
# 	@echo "Created $(BONUS_NAME)"

%.o: %.c
	@$(CC) $(CFLAGS) $(IFLAGS) -c $< -o $@

clean:
	@echo "Removing objects files..."
	@make -C $(LIBFT_DIR) clean
	@rm -f $(OBJ) #$(BOBJ)
	@echo "Objects files removed."

fclean: clean
	@echo "Removing $(NAME)..."
	@make -C $(LIBFT_DIR) fclean
	@rm -f $(NAME) #$(BONUS_NAME)
	@echo "$(NAME) removed."

re: fclean all

debug: CFLAGS += -g -fpic
debug: clean all
	@echo "Enable debug mode"

valgrind:
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./fdf test_maps/pyramide.fdf

fsanitize: CFLAGS += -fsanitize=address,leak -g3 -O1
fsanitize: clean all
	@echo "AddressSanitizer enabled for $(NAME)"

fsan: fsanitize
	./$(NAME) test_maps/julia.fdf

.PHONY: all clean fclean re debug valgrind fsanitize fsan
