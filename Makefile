
CC=gcc

run: g.exe
	g.exe

g.exe:
	$(CC) -I./thirdparty/raylib/src/ -L./thirdparty/raylib/src/ main.c -o g.exe -g -lraylib -lm -luser32 -lwinmm -lpthread -lgdi32

