#ifndef WRBG_UI_H
#define WRBG_UI_H
#include "game.h"
void screen_show(const Game *g, int screen);
int text_command(char *line, int size);
void graphics_screen(const Game *g, int screen);
int graphics_save(const char *path);
#endif
