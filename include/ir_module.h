#pragma once
#include <Arduino.h>
#include <IRremoteESP8266.h>
#include <IRsend.h>
#include <IRrecv.h>
#include <IRutils.h>

const uint16_t kRecvPin = 1; 
const uint16_t kIrLedPin = 2; 

extern decode_type_t last_protocol;
extern uint64_t last_value;
extern uint16_t last_bits;
extern bool has_capture;

enum Mode { 
    START_SCREEN, 
    MAIN_MENU, 
    CLONER_MODE, 
    NAMING, 
    BRAND_MENU, 
    LIST_SD, 
    CONFIRM_DELETE, 
    TOOLS_MENU,
    JAMMER_MODE,
    AC_BRUTE_FORCE,
    TV_BRUTE_FORCE // Nuevo estado
};

void setupIR();
bool recordIR();
void replayIR();
void sendDirect(decode_type_t protocol, uint64_t value, uint16_t bits);
void runACBruteForce();
void runTVBruteForce(); // Nueva ráfaga universal
void runIRJammer(); 
void sendMirageAC(bool powerOn);
void sendSamsungPower();
void sendLGPower();
void sendSonyPower();
decode_type_t strToDecodeType(String protoStr);