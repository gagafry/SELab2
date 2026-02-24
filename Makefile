CC = clang

CFLAGS = -std=c11 -Wall -Wextra -O2 -I./inc -I./resource/libs/include

LDFLAGS = -L./resource/libs/lib -Wl,-rpath='$$ORIGIN/resource/libs/lib' -lSDL3 -lSDL3_image -lcglm -lm

SRC = $(wildcard src/*.c)
EXEC = endgame

all: $(EXEC)

$(EXEC): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $@ $(LDFLAGS)

clean:
	rm -f $(EXEC)

.PHONY: all clean