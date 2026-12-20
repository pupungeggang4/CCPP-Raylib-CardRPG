RAYLIB = $(shell pkg-config --libs --cflags raylib)

linux-dev:
	mkdir -p save && \
	gcc src/*.c src/*/*.c -o main.out -Iinclude -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

mac-dev:
	mkdir -p save && \
	gcc src/*.c src/*/*.c -o main.out -Iinclude $(RAYLIB)

dummy:

