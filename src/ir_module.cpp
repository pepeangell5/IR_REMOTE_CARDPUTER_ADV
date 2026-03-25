#include "ir_module.h"
#include <M5Cardputer.h>

// --- INSTANCIAS Y VARIABLES ---
IRsend irsend(kIrLedPin);
IRrecv irrecv(kRecvPin);
decode_results results;

decode_type_t last_protocol = UNKNOWN;
uint64_t last_value = 0;
uint16_t last_bits = 0;
bool has_capture = false;

extern void drawHeader(const char* title, uint16_t color);

void setupIR() {
    irsend.begin();
    irrecv.enableIRIn();
}

bool recordIR() {
    if (irrecv.decode(&results)) {
        last_protocol = results.decode_type;
        last_value = results.value;
        last_bits = results.bits;
        has_capture = true;
        irrecv.resume(); 
        return true;
    }
    return false;
}

void replayIR() {
    if (!has_capture) return;
    sendDirect(last_protocol, last_value, last_bits);
}

void sendDirect(decode_type_t protocol, uint64_t value, uint16_t bits) {
    if (protocol != UNKNOWN) {
        irsend.send(protocol, value, bits);
        M5Cardputer.Speaker.tone(2000, 50);
    }
}

// --- HERRAMIENTAS DE ATAQUE ---

void runACBruteForce() {
    struct ACProtocol {
        decode_type_t type;
        uint64_t offCode;
        uint16_t bits;
        const char* name;
    };

    ACProtocol list[] = {
        {GREE, 0x0908000050020000, 64, "MIRAGE/GREE"},
        {MIDEA, 0xB24D1F20, 32, "MIDEA/CARRIER"},
        {SAMSUNG_AC, 0x02B20F000000C001, 64, "SAMSUNG AC"},
        {LG, 0x88C0051, 28, "LG AC"},
        {DAIKIN, 0x11DA27F000000000, 64, "DAIKIN"}
    };

    M5Cardputer.Display.fillScreen(BLACK);
    drawHeader(" AC BRUTE FORCE ", RED);

    for (int i = 0; i < 5; i++) {
        int barWidth = (i + 1) * (200 / 5);
        M5Cardputer.Display.fillRect(20, 100, barWidth, 8, GREEN); // Bajado a Y=100
        M5Cardputer.Display.drawRect(20, 100, 200, 8, WHITE);
        
        M5Cardputer.Display.fillRect(0, 60, 240, 25, BLACK);
        M5Cardputer.Display.drawCenterString(list[i].name, 120, 70);

        for(int r = 0; r < 2; r++) {
            irsend.send(list[i].type, list[i].offCode, list[i].bits);
            delay(50);
        }
        M5Cardputer.Speaker.tone(1200, 30);
        delay(150);
    }
}

void runTVBruteForce() {
    struct TVProtocol {
        decode_type_t type;
        uint64_t offCode;
        uint16_t bits;
        const char* name;
    };

    TVProtocol list[] = {
        {SAMSUNG, 0xE0E040BF, 32, "SAMSUNG"},
        {LG, 0x20DF10EF, 32, "LG"},
        {SONY, 0xA90, 12, "SONY"},
        {PANASONIC, 0x100BCBD, 48, "PANASONIC"},
        {NEC, 0x04FB, 32, "GENERIC/TCL"},
        {SHARP, 0x41A2, 15, "SHARP"}
    };

    M5Cardputer.Display.fillScreen(BLACK);
    drawHeader(" TV BRUTE FORCE ", RED);

    for (int i = 0; i < 6; i++) {
        int barWidth = (i + 1) * (200 / 6);
        M5Cardputer.Display.fillRect(20, 100, barWidth, 8, CYAN); // Bajado a Y=100
        M5Cardputer.Display.drawRect(20, 100, 200, 8, WHITE);
        
        M5Cardputer.Display.fillRect(0, 60, 240, 25, BLACK);
        M5Cardputer.Display.drawCenterString(list[i].name, 120, 70);

        irsend.send(list[i].type, list[i].offCode, list[i].bits);
        M5Cardputer.Speaker.tone(1800, 40);
        delay(150);
    }
}

void runIRJammer() {
    uint16_t frequencies[] = {38, 36, 40, 56}; 
    for (uint16_t freq : frequencies) {
        irsend.enableIROut(freq); 
        for (int i = 0; i < 8; i++) {
            irsend.mark(4000);
            irsend.space(500);
        }
    }
    M5Cardputer.Speaker.tone(2500, 5); 
}

void sendMirageAC(bool powerOn) {
    uint64_t code = powerOn ? 0x0908000050020050 : 0x0908000050020000;
    irsend.send(GREE, code, 64);
    M5Cardputer.Speaker.tone(1500, 100);
}

void sendSamsungPower() { sendDirect(SAMSUNG, 0xE0E040BF, 32); }
void sendLGPower()      { sendDirect(LG, 0x20DF10EF, 32); }
void sendSonyPower()    { sendDirect(SONY, 0xA90, 12); }

decode_type_t strToDecodeType(String protoStr) {
    protoStr.toUpperCase();
    if (protoStr == "NEC") return NEC;
    if (protoStr == "SAMSUNG") return SAMSUNG;
    if (protoStr == "SONY") return SONY;
    if (protoStr == "LG") return LG;
    if (protoStr == "GREE") return GREE;
    if (protoStr == "MIDEA") return MIDEA;
    return UNKNOWN;
}