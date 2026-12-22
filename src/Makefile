# *** variable ***

CC = cc -Wall -Wextra -Werror
BUFFER_SIZE ?= 42
SUNSET_WINDOW_WIDTH ?= 1920
SUNSET_WINDOW_HEIGHT ?= 1080
WINDOW_CFLAGS = -D SUNSET_WINDOW_WIDTH=$(SUNSET_WINDOW_WIDTH) \
                -D SUNSET_WINDOW_HEIGHT=$(SUNSET_WINDOW_HEIGHT)

LIB_DIR = ../lib/
LIBRARY_sun42 = $(LIB_DIR)sun42.a
SRC_sun42 = $(filter-out $(wildcard visualize/*/*.c), $(wildcard */*/*.c))
OBJ_sun42 = $(patsubst %.c, obj/%.o, $(SRC_sun42))

LIBRARY_motif42 = $(LIB_DIR)motif42.a
SRC_motif42 = $(wildcard visualize/motif/*.c) $(wildcard visualize/raster/*.c) $(wildcard utils/*/*.c)
OBJ_motif42 = $(patsubst %.c, obj/%.o, $(SRC_motif42))

LIBRARY_visualize42 = $(LIB_DIR)sun42_visualize.a
SRC_visualize42 = $(wildcard */*/*.c)
OBJ_visualize42 = $(patsubst %.c, obj/%.o, $(SRC_visualize42))

LIBRARY = $(LIBRARY_sun42) $(LIBRARY_motif42) $(LIBRARY_visualize42)

# *** create library ***

all: $(LIBRARY)

$(LIBRARY_sun42): $(OBJ_sun42)
	@mkdir -p $(@D)
	ar rcs $@ $^

$(LIBRARY_visualize42): $(OBJ_visualize42)
	@mkdir -p $(@D)
	ar rcs $@ $^

$(LIBRARY_motif42): $(OBJ_motif42)
	@mkdir -p $(@D)
	ar rcs $@ $^

obj/%.o: %.c
	@mkdir -p $(@D)
	$(CC) -c $< -o $@

obj/input/get_next_line/%.o: input/get_next_line/%.c
	@mkdir -p $(@D)
	$(CC) -D BUFFER_SIZE=$(BUFFER_SIZE) -c $< -o $@

obj/visualize/motif/%.o: visualize/motif/%.c 
	@mkdir -p $(@D)
	$(CC) $(WINDOW_CFLAGS) -c $< -o $@

obj/visualize/window/%.o: visualize/window/%.c 
	@mkdir -p $(@D)
	$(CC) $(WINDOW_CFLAGS) -c $< -o $@

# *** clean ***
# https://askubuntu.com/questions/802996/how-to-remove-directory-with-all-of-its-contents
clean:
	rm -r -f ../lib/
	rm -r -f obj/
	rm -f $(LIBRARY)

re: clean
	make all

.PHONY: all clean re
