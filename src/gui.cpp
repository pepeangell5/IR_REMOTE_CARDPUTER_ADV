#include "gui.h"

void drawHeader(const char* title, uint16_t color) {
    M5Cardputer.Display.fillRect(0, 0, 240, 20, color);
    M5Cardputer.Display.setTextColor(BLACK);
    M5Cardputer.Display.setTextSize(1);
    M5Cardputer.Display.drawCenterString(title, 120, 5);
}

void drawStart() {
    M5Cardputer.Display.fillScreen(COLOR_BG);
    M5Cardputer.Display.setTextColor(COLOR_SCAN);
    M5Cardputer.Display.setTextSize(2);
    M5Cardputer.Display.drawCenterString("ADV_KILL v0.6", 120, 30);
    M5Cardputer.Display.setTextSize(1);
    M5Cardputer.Display.setTextColor(WHITE);
    M5Cardputer.Display.drawCenterString("MODULAR HYBRID SYSTEM", 120, 65);
    M5Cardputer.Display.setTextColor(0x7BEF);
    M5Cardputer.Display.drawCenterString("ENTER para SCAN", 120, 100);
}

void drawStatus(const char* msg, uint16_t color) {
    M5Cardputer.Display.fillRect(0, 115, 240, 20, BLACK);
    M5Cardputer.Display.setTextColor(color);
    M5Cardputer.Display.drawCenterString(msg, 120, 120);
}