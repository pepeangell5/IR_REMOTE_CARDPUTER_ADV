#pragma once
#include <M5Cardputer.h>

#define COLOR_SCAN  0x07E0 
#define COLOR_KILL  0xF800 
#define COLOR_BG    0x0000 
#define COLOR_SEL   0x3186 

void drawHeader(const char* title, uint16_t color);
void drawStart();
void drawStatus(const char* msg, uint16_t color);