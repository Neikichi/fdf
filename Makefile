NAME = fdf

SRC_DIR = src
INC_DIR = include
LIBFT_DIR = libft

## MLX
MLX_DIR = minilibx-linux
LIB_MLX = $(MLX_DIR)/libmlx_Linux.a
1X_FLAGS = -lXext -lX11 -lm -lz

SRC = \
	  $(SRC_DIR)/color.c \
	  $(SRC_DIR)/fdf.c \
	  $(SRC_DIR)/ft_word_count.c \
	  $(SRC_DIR)/isometric.c \
	  $(SRC_DIR)/keyhook.c \
	  $(SRC_DIR)/keyhook2.c \
	  $(SRC_DIR)/keyhook3.c \
	  $(SRC_DIR)/line.c \
	  $(SRC_DIR)/map.c \
	  $(SRC_DIR)/map2.c \
	  $(SRC_DIR)/menu.c \
	  $(SRC_DIR)/menu2.c \
	  $(SRC_DIR)/menu3.c \
	  $(SRC_DIR)/parallel.c \
	  $(SRC_DIR)/rotate.c \
	  $(SRC_DIR)/scale_offset.c \
	  $(SRC_DIR)/utils.c \
	  $(SRC_DIR)/utils2.c \
	  $(SRC_DIR)/utils3.c

OBJ = $(SRC:$(SRC_DIR)/%.c=$(SRC_DIR)/%.o)

CC = cc
CFLAGS = -Wall -Wextra -Werror
IFLAGS = -I$(INC_DIR) -I$(LIBFT_DIR)/$(INC_DIR) -I$(MLX_DIR)
LFLAGS = -l$(LIBFT_DIR)/libft.a
LIBFT = $(LIBFT_DIR)/libft.a
AR = ar
ARFLAGS = rcs

all: $(NAME)

$(NAME): $(OBJ) $(LIBFT) $(LIB_MLX)
	@echo "Creating $(NAME)..."
	@$(CC) $(CFLAGS) $(IFLAGS) $(OBJ) $(LIBFT) $(LIB_MLX) $(1X_FLAGS) -o $(NAME) 
	@echo "Created $(NAME)"

$(LIBFT):
	@make -C $(LIBFT_DIR) all

$(LIB_MLX):
	@make -C $(MLX_DIR) all

bonus: all

%.o: %.c
	@$(CC) $(CFLAGS) $(IFLAGS) -c $< -o $@

clean:
	@echo "Removing objects files..."
	@make -C $(LIBFT_DIR) clean
	@make -C $(MLX_DIR) clean
	@rm -f $(OBJ)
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

# fsanitize: CFLAGS += -fsanitize=address,leak -g3 -O1
# fsanitize: clean all
# 	@echo "AddressSanitizer enabled for $(NAME)"
#
# fsan: fsanitize
# 	./$(NAME) test_maps/pyramide.fdf

.PHONY: all clean fclean re bonus debug valgrind #fsanitize fsan
