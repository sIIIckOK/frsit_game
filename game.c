#include "thirdparty/raylib/src/raylib.h"
#include <stdint.h>
#include <stdlib.h>

typedef struct {
} Game_State;

void game_init(Game_State* gs) {
}

typedef struct {
    size_t count;
    size_t cap;
    uint8_t* data;
} Draw_Cmd_Buffer;

typedef enum {
    DRAW_RECT,
} Draw_Cmd_Type;

typedef struct {
    Draw_Cmd_Type type;
    size_t size;
} Draw_Cmd_Header;

typedef struct {
    int x;
    int y;
    int w;
    int h;
} Draw_Cmd_Rect;

void draw_buf_push(Draw_Cmd_Buffer* buf, uint8_t* data, size_t size) {
    if (buf->count + size >= buf->cap) {
        buf->cap++; buf->cap*=2;
        buf->data = realloc(buf->data, buf->cap);
    }
    memcpy(buf->data + buf->count, data, size);
    buf->count += size;
}

void draw_rect(Draw_Cmd_Buffer* buf, Draw_Cmd_Rect rect) {
    Draw_Cmd_Header header = (Draw_Cmd_Header){
        .type = DRAW_RECT,
        .size = sizeof(rect),
    };
    draw_buf_push(buf, (uint8_t*) &header, sizeof(header));
    draw_buf_push(buf, (uint8_t*) &rect, sizeof(rect));
}

void game_update(Game_State* gs, Draw_Cmd_Buffer* buf) {
    Draw_Cmd_Rect rect = (Draw_Cmd_Rect){
        .x = 8, .y = 9, 
        .w = 59, .h = 21,
    };
    draw_rect(buf, rect);
}





