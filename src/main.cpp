#include <M5Cardputer.h>
#include "ir_module.h"
#include "storage.h"

// --- VARIABLES GLOBALES ---
Mode currentState = START_SCREEN;
String inputName = "";
std::vector<String> savedRemotes;
int selectedIdx = 0;

// --- PROTOTIPOS DE FUNCIONES ---
void drawStartScreen();
void drawMainMenu();
void drawToolsMenu();
void drawClonerUI();
void drawBrandMenu();
void drawSDList();
void drawConfirmDelete();
void fireFromSD(int index);
extern void drawHeader(const char* title, uint16_t color);

// --- PANTALLAS DE INTERFAZ ---

void drawStartScreen() {
    M5Cardputer.Display.fillScreen(BLACK);
    M5Cardputer.Display.setTextColor(CYAN);
    M5Cardputer.Display.setTextSize(3); 
    M5Cardputer.Display.drawCenterString("IR REMOTE", 120, 45);
    M5Cardputer.Display.setTextColor(WHITE);
    M5Cardputer.Display.setTextSize(1);
    M5Cardputer.Display.drawCenterString("By: PepeAngell", 120, 90);
    M5Cardputer.Display.setTextColor(0x7BEF); 
    M5Cardputer.Display.drawCenterString("Presiona cualquier tecla", 120, 115);
}

void drawMainMenu() {
    M5Cardputer.Display.fillScreen(BLACK);
    drawHeader(" IR_REMOTE - MENU ", CYAN);
    M5Cardputer.Display.setTextColor(WHITE);
    M5Cardputer.Display.setCursor(10, 35);
    M5Cardputer.Display.println("1. CLONADOR (Rec/Play)");
    M5Cardputer.Display.println("2. MIS MANDOS (SD Card)");
    M5Cardputer.Display.println("3. MARCAS TV (Fijos)");
    M5Cardputer.Display.setTextColor(YELLOW);
    M5Cardputer.Display.println("4. HERRAMIENTAS (Tools)");
    M5Cardputer.Display.setTextColor(ORANGE);
    M5Cardputer.Display.drawCenterString("Selecciona categoria", 120, 115);
}

void drawToolsMenu() {
    M5Cardputer.Display.fillScreen(BLACK);
    drawHeader(" TOOLS & ATTACK ", RED);
    M5Cardputer.Display.setTextColor(WHITE);
    M5Cardputer.Display.setCursor(10, 35);
    M5Cardputer.Display.println("A. AC BRUTE FORCE (Off)");
    M5Cardputer.Display.println("B. TV BRUTE FORCE (Off)"); 
    M5Cardputer.Display.println("J. IR JAMMER (Inhibidor)");
    M5Cardputer.Display.setTextColor(ORANGE);
    M5Cardputer.Display.drawCenterString("BACKSPACE para volver", 120, 115);
}

void drawClonerUI() {
    M5Cardputer.Display.fillScreen(BLACK);
    drawHeader(" MODO CLONADOR ", CYAN);
    if (has_capture) {
        M5Cardputer.Display.setTextColor(GREEN);
        M5Cardputer.Display.setCursor(10, 40);
        M5Cardputer.Display.printf("Captura: %s", typeToString(last_protocol).c_str());
        M5Cardputer.Display.setCursor(10, 55);
        M5Cardputer.Display.printf("HEX: 0x%llX", last_value);
        M5Cardputer.Display.setTextColor(WHITE);
        M5Cardputer.Display.drawCenterString("'S': Enviar | 'M': Guardar", 120, 85);
    } else {
        M5Cardputer.Display.setTextColor(0x7BEF); 
        M5Cardputer.Display.drawCenterString("Esperando lectura...", 120, 60);
    }
    M5Cardputer.Display.setTextColor(ORANGE);
    M5Cardputer.Display.drawCenterString("'R': Rec | BACK: Volver", 120, 110);
}

void drawBrandMenu() {
    M5Cardputer.Display.fillScreen(BLACK);
    drawHeader(" CODIGOS FIJOS ", 0x07E0);
    M5Cardputer.Display.setTextColor(WHITE);
    M5Cardputer.Display.setCursor(10, 35);
    M5Cardputer.Display.println("1. Mirage AC (Gree)");
    M5Cardputer.Display.println("2. Samsung TV Power");
    M5Cardputer.Display.println("3. LG TV Power");
    M5Cardputer.Display.println("4. Sony TV Power");
    M5Cardputer.Display.setTextColor(ORANGE);
    M5Cardputer.Display.drawCenterString("BACKSPACE para volver", 120, 115);
}

void drawSDList() {
    M5Cardputer.Display.fillScreen(BLACK);
    drawHeader(" MIS MANDOS (SD) ", 0x7BEF);
    if (savedRemotes.empty()) {
        M5Cardputer.Display.drawCenterString("Lista vacia", 120, 60);
    } else {
        for (int i = 0; i < (int)savedRemotes.size(); i++) {
            int y = 30 + (i * 15);
            if (i == selectedIdx) {
                M5Cardputer.Display.fillRect(0, y - 2, 240, 14, 0x18E3);
                M5Cardputer.Display.setTextColor(WHITE);
            } else { M5Cardputer.Display.setTextColor(0x7BEF); }
            M5Cardputer.Display.setCursor(10, y);
            M5Cardputer.Display.print(savedRemotes[i]);
            if (y > 100) break;
        }
    }
    M5Cardputer.Display.setTextColor(ORANGE);
    M5Cardputer.Display.drawCenterString("ENTER: Send | 'X': Del | BACK: Out", 120, 118);
}

void drawConfirmDelete() {
    M5Cardputer.Display.fillScreen(BLACK);
    drawHeader(" CONFIRMAR ", 0xF800);
    M5Cardputer.Display.drawCenterString("¿Borrar elemento?", 120, 50);
    M5Cardputer.Display.drawCenterString(savedRemotes[selectedIdx].c_str(), 120, 70);
    M5Cardputer.Display.drawCenterString("ENTER: SI | BACK: NO", 120, 100);
}

void fireFromSD(int index) {
    String rawData = getCommandData(index);
    if (rawData == "") return;
    int protoPos = rawData.indexOf("PROTO:") + 6;
    int hexPos   = rawData.indexOf("|HEX:") + 5;
    int bitsPos  = rawData.indexOf("|BITS:") + 6;
    String protoStr = rawData.substring(protoPos, rawData.indexOf("|", protoPos));
    String hexStr   = rawData.substring(hexPos, rawData.indexOf("|", hexPos));
    int bitsVal     = rawData.substring(bitsPos).toInt();
    uint64_t val = strtoull(hexStr.c_str(), NULL, 16);
    decode_type_t protocol = strToDecodeType(protoStr);
    sendDirect(protocol, val, bitsVal);
    M5Cardputer.Display.fillRect(0, 0, 240, 5, GREEN);
    delay(100);
    drawSDList();
}

// --- SETUP Y LOOP ---

void setup() {
    auto cfg = M5.config();
    M5Cardputer.begin(cfg, true);
    M5Cardputer.Display.setRotation(1);
    setupIR();
    setupSD();
    drawStartScreen(); 
}

void loop() {
    M5Cardputer.update();

    if (currentState == START_SCREEN) {
        if (M5Cardputer.Keyboard.isPressed()) { currentState = MAIN_MENU; drawMainMenu(); delay(200); }
        return;
    }

    if (currentState == MAIN_MENU) {
        if (M5Cardputer.Keyboard.isPressed()) {
            if (M5Cardputer.Keyboard.isKeyPressed('1')) { currentState = CLONER_MODE; drawClonerUI(); }
            else if (M5Cardputer.Keyboard.isKeyPressed('2')) { savedRemotes = getSavedNames(); currentState = LIST_SD; selectedIdx = 0; drawSDList(); }
            else if (M5Cardputer.Keyboard.isKeyPressed('3')) { currentState = BRAND_MENU; drawBrandMenu(); }
            else if (M5Cardputer.Keyboard.isKeyPressed('4')) { currentState = TOOLS_MENU; drawToolsMenu(); }
            delay(200);
        }
    } 

    else if (currentState == TOOLS_MENU) {
        if (M5Cardputer.Keyboard.isPressed()) {
            if (M5Cardputer.Keyboard.isKeyPressed('a')) { runACBruteForce(); drawToolsMenu(); }
            else if (M5Cardputer.Keyboard.isKeyPressed('b')) { runTVBruteForce(); drawToolsMenu(); }
            else if (M5Cardputer.Keyboard.isKeyPressed('j')) { 
                currentState = JAMMER_MODE; 
                M5Cardputer.Display.fillScreen(BLACK); 
                drawHeader(" JAMMER ACTIVE ", RED);
            }
            else if (M5Cardputer.Keyboard.isKeyPressed(KEY_BACKSPACE)) { currentState = MAIN_MENU; drawMainMenu(); }
            delay(200);
        }
    }

    else if (currentState == JAMMER_MODE) {
        static int radius = 0;
        static int lastRadius = 0;
        
        runIRJammer(); 

        // Parámetros de la animación limitados para no tocar el encabezado (Y < 30)
        int centerX = 120;
        int centerY = 80;

        // Borrar círculo anterior
        M5Cardputer.Display.drawCircle(centerX, centerY, lastRadius, BLACK);
        // Dibujar nuevo círculo (Radio máximo 45 para no solapar arriba ni abajo)
        M5Cardputer.Display.drawCircle(centerX, centerY, radius, RED);
        
        lastRadius = radius;
        radius += 3;
        
        if(radius > 45) {
            radius = 0;
            // Limpieza del área central para el texto
            M5Cardputer.Display.fillRect(centerX - 80, centerY - 20, 160, 40, BLACK);
            M5Cardputer.Display.drawCenterString("BLOQUEANDO...", centerX, centerY - 5);
        }

        if (M5Cardputer.Keyboard.isKeyPressed(KEY_BACKSPACE)) { 
            currentState = TOOLS_MENU; 
            drawToolsMenu(); 
            delay(200); 
        }
    }

    else if (currentState == CLONER_MODE) {
        if (M5Cardputer.Keyboard.isPressed()) {
            if (M5Cardputer.Keyboard.isKeyPressed('r')) {
                M5Cardputer.Display.fillRect(0, 50, 240, 30, BLACK);
                M5Cardputer.Display.drawCenterString("ESCUCHANDO...", 120, 60);
                if (recordIR()) { M5Cardputer.Speaker.tone(1000, 100); drawClonerUI(); }
            }
            else if (M5Cardputer.Keyboard.isKeyPressed('s') && has_capture) { replayIR(); }
            else if (M5Cardputer.Keyboard.isKeyPressed('m') && has_capture) { currentState = NAMING; inputName = ""; M5Cardputer.Display.fillScreen(BLACK); }
            else if (M5Cardputer.Keyboard.isKeyPressed(KEY_BACKSPACE)) { currentState = MAIN_MENU; drawMainMenu(); }
            delay(200);
        }
    }

    else if (currentState == BRAND_MENU) {
        if (M5Cardputer.Keyboard.isPressed()) {
            if (M5Cardputer.Keyboard.isKeyPressed('1')) sendMirageAC(true);
            if (M5Cardputer.Keyboard.isKeyPressed('2')) sendSamsungPower();
            if (M5Cardputer.Keyboard.isKeyPressed('3')) sendLGPower();
            if (M5Cardputer.Keyboard.isKeyPressed('4')) sendSonyPower();
            if (M5Cardputer.Keyboard.isKeyPressed(KEY_BACKSPACE)) { currentState = MAIN_MENU; drawMainMenu(); }
            delay(200);
        }
    }

    else if (currentState == NAMING) {
        if (M5Cardputer.Keyboard.isPressed()) {
            if (M5Cardputer.Keyboard.isKeyPressed(KEY_ENTER)) {
                saveToSD(inputName, typeToString(last_protocol).c_str(), String(last_value, HEX), last_bits);
                currentState = CLONER_MODE; drawClonerUI();
            } 
            else if (M5Cardputer.Keyboard.isKeyPressed(KEY_BACKSPACE)) { if (!inputName.isEmpty()) inputName.remove(inputName.length() - 1); } 
            else {
                for (int i = 32; i <= 126; i++) {
                    if (M5Cardputer.Keyboard.isKeyPressed((char)i)) { if (inputName.length() < 20) inputName += (char)i; delay(150); }
                }
            }
            M5Cardputer.Display.fillRect(0, 50, 240, 30, 0x18E3);
            M5Cardputer.Display.drawCenterString(inputName.c_str(), 120, 60);
        }
    }

    else if (currentState == LIST_SD) {
        if (M5Cardputer.Keyboard.isPressed()) {
            if (M5Cardputer.Keyboard.isKeyPressed('.')) { if(!savedRemotes.empty()){selectedIdx = (selectedIdx + 1) % savedRemotes.size(); drawSDList(); delay(150);} }
            else if (M5Cardputer.Keyboard.isKeyPressed(';')) { if(!savedRemotes.empty()){selectedIdx = (selectedIdx <= 0) ? savedRemotes.size() - 1 : selectedIdx - 1; drawSDList(); delay(150);} }
            else if (M5Cardputer.Keyboard.isKeyPressed('x')) { if(!savedRemotes.empty()){currentState = CONFIRM_DELETE; drawConfirmDelete(); delay(200);} }
            else if (M5Cardputer.Keyboard.isKeyPressed(KEY_ENTER)) { if(!savedRemotes.empty()) fireFromSD(selectedIdx); }
            else if (M5Cardputer.Keyboard.isKeyPressed(KEY_BACKSPACE)) { currentState = MAIN_MENU; drawMainMenu(); }
            delay(100);
        }
    }

    else if (currentState == CONFIRM_DELETE) {
        if (M5Cardputer.Keyboard.isPressed()) {
            if (M5Cardputer.Keyboard.isKeyPressed(KEY_ENTER)) {
                deleteFromSD(selectedIdx);
                savedRemotes = getSavedNames(); 
                currentState = LIST_SD;
                drawSDList();
            }
            else if (M5Cardputer.Keyboard.isKeyPressed(KEY_BACKSPACE)) { currentState = LIST_SD; drawSDList(); }
            delay(200);
        }
    }
}