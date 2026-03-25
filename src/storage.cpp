#include "storage.h"
#include <SD.h>
#include <SPI.h>
#include <M5Cardputer.h>

#define SD_SPI_SCK  40
#define SD_SPI_MISO 39
#define SD_SPI_MOSI 14
#define SD_SPI_CS   12

void setupSD() {
    SPI.begin(SD_SPI_SCK, SD_SPI_MISO, SD_SPI_MOSI, SD_SPI_CS);
    if (!SD.begin(SD_SPI_CS)) {
        Serial.println("SD Error");
    }
}

void saveToSD(String name, String protocol, String hexValue, int bits) {
    File file = SD.open("/my_remotes.txt", FILE_APPEND);
    if (file) {
        file.printf("NAME:%s|PROTO:%s|HEX:%s|BITS:%d\n", 
                    name.c_str(), protocol.c_str(), hexValue.c_str(), bits);
        file.close();
        M5Cardputer.Speaker.tone(1500, 200);
    }
}

std::vector<String> getSavedNames() {
    std::vector<String> names;
    File file = SD.open("/my_remotes.txt");
    if (file) {
        while (file.available()) {
            String line = file.readStringUntil('\n');
            if (line.startsWith("NAME:")) {
                int pos = line.indexOf('|');
                if (pos != -1) names.push_back(line.substring(5, pos));
            }
        }
        file.close();
    }
    return names;
}

String getCommandData(int index) {
    File file = SD.open("/my_remotes.txt");
    if (!file) return "";
    int count = 0;
    while (file.available()) {
        String line = file.readStringUntil('\n');
        if (line.length() > 5) {
            if (count == index) {
                file.close();
                return line;
            }
            count++;
        }
    }
    file.close();
    return "";
} 

void deleteFromSD(int index) {
    std::vector<String> allLines;
    File file = SD.open("/my_remotes.txt", FILE_READ);
    
    int count = 0;
    if (file) {
        while (file.available()) {
            String line = file.readStringUntil('\n');
            if (line.length() > 5) {
                if (count != index) {
                    allLines.push_back(line);
                }
                count++;
            }
        }
        file.close();
    }

    SD.remove("/my_remotes.txt");
    File outFile = SD.open("/my_remotes.txt", FILE_WRITE);
    if (outFile) {
        for (String l : allLines) {
            outFile.println(l);
        }
        outFile.close();
        M5Cardputer.Speaker.tone(500, 500); 
    }
}