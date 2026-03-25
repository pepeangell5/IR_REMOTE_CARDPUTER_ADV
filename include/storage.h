#pragma once
#include <Arduino.h>
#include <vector>

void setupSD();
void saveToSD(String name, String protocol, String hexValue, int bits);
std::vector<String> getSavedNames();
String getCommandData(int index);
void deleteFromSD(int index); 