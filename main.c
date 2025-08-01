#include <stdio.h>
#include <string.h>
#include "./thirdparty/raylib/src/raylib.h"
#include "./game.c"

#define SCREEN_FACTOR 100
#define SCREEN_WIDTH  (16 * SCREEN_FACTOR)
#define SCREEN_HEIGHT (9  * SCREEN_FACTOR)


void render(Draw_Cmd_Buffer* buf) {
    uint8_t* ptr = buf->data;
    Draw_Cmd_Header* header = (Draw_Cmd_Header*) ptr;
    ptr += sizeof(Draw_Cmd_Header);
    switch (header->type) {
        case DRAW_RECT: {
            Draw_Cmd_Rect* rect = (Draw_Cmd_Rect*) ptr;
            DrawRectangle(rect->x, rect->y, rect->w, rect->h, RED);
        } break;
        default: {
        } break;
    }
}

int main() {
	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "World");
    Game_State gs;
    Draw_Cmd_Buffer buf = {0};
    #define DEFAULT_BUF_SIZE 1024;
    buf.cap = DEFAULT_BUF_SIZE;
    buf.data = malloc(buf.cap);

    game_init(&gs);
    while(!WindowShouldClose()) {
        BeginDrawing();
        game_update(&gs, &buf);
        ClearBackground(BLACK);
        render(&buf);
        EndDrawing();
        buf.count = 0;
	}
}

