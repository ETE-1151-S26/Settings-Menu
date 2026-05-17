#include "system_state.hpp"
#include "pinDefinitions.hpp"
#include <WiFi.h>
#include <time.h>

void updateClock() {
    if (millis() - lastDisplayUpdate >= ((unsigned long)screenRefreshSeconds * 1000)) {
        lastDisplayUpdate = millis();
        renderInterface();
    }
}

void scanLocalNetworks() {
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();
    delay(100);

    int n = WiFi.scanNetworks();
    
    if (n <= 0) {
        discoveredWiFiCount = 0;
    } else {
        discoveredWiFiCount = (n > MAX_WIFI_COUNT) ? MAX_WIFI_COUNT : n;
        for (int i = 0; i < discoveredWiFiCount; ++i) {
            availableNetworks[i] = WiFi.SSID(i);
        }
    }
    selectedWiFiIndex = 0; 
}

void attemptWiFiConnection() {
    WiFi.disconnect(true);
    WiFi.begin(selectedSSID.c_str(), enteredPassword.c_str());
    
    int counter = 0;
    while (WiFi.status() != WL_CONNECTED && counter < 20) {
        delay(500);
        Serial.print(".");
        counter++;
    }
    
    if(WiFi.status() == WL_CONNECTED) {
        configTzTime("PST8PDT,M3.2.0,M11.1.0", "pool.ntp.org");
    }
    
    currentState = STATE_MAIN_MENU;
    renderInterface();
}

void handleNavigation() {
    bool inputDetected = false;

    // dial rolled up / forward
    if (digitalRead(PIN_DIAL_UP) == LOW) {
        delay(150); 
        inputDetected = true;
        
        switch(currentState) {
            case STATE_MAIN_MENU:
                mainSelection = (mainSelection - 1 + 2) % 2;
                break;
            case STATE_REFRESH_SUBMENU:
                screenRefreshSeconds += 30;
                if (screenRefreshSeconds > 300) screenRefreshSeconds = 30;
                break;
            case STATE_WIFI_LIST:
                selectedWiFiIndex = (selectedWiFiIndex - 1 + (discoveredWiFiCount + 1)) % (discoveredWiFiCount + 1);
                break;
            case STATE_PASSWORD_INPUT:
                keyboardIndex = (keyboardIndex - 1 + KEYBOARD_SIZE) % KEYBOARD_SIZE;
                break;
            default:
                break;
        }
        while(digitalRead(PIN_DIAL_UP) == LOW);
    }

    // dial rolled down / backward
    if (digitalRead(PIN_DIAL_DOWN) == LOW) {
        delay(150);
        inputDetected = true;
        
        switch(currentState) {
            case STATE_MAIN_MENU:
                mainSelection = (mainSelection + 1) % 2;
                break;
            case STATE_REFRESH_SUBMENU:
                screenRefreshSeconds -= 30;
                if (screenRefreshSeconds < 30) screenRefreshSeconds = 300;
                break;
            case STATE_WIFI_LIST:
                selectedWiFiIndex = (selectedWiFiIndex + 1) % (discoveredWiFiCount + 1);
                break;
            case STATE_PASSWORD_INPUT:
                keyboardIndex = (keyboardIndex + 1) % KEYBOARD_SIZE;
                break;
            default:
                break;
        }
        while(digitalRead(PIN_DIAL_DOWN) == LOW);
    }

    // dial pushed down / selected
    if (digitalRead(PIN_DIAL_PUSH) == LOW) {
        delay(200);
        inputDetected = true;
        
        switch(currentState) {
            case STATE_MAIN_MENU:
                if (mainSelection == 0) {
                    currentState = STATE_REFRESH_SUBMENU;
                } else if (mainSelection == 1) {
                    Serial.println("Scanning Airwaves...");
                    scanLocalNetworks(); 
                    currentState = STATE_WIFI_LIST;
                }
                break;
                
            case STATE_REFRESH_SUBMENU:
                currentState = STATE_MAIN_MENU; 
                break;
                
            case STATE_WIFI_LIST:
                if (selectedWiFiIndex == discoveredWiFiCount) {
                    currentState = STATE_MAIN_MENU; 
                } else {
                    if(discoveredWiFiCount > 0) {
                        selectedSSID = availableNetworks[selectedWiFiIndex];
                        enteredPassword = ""; 
                        keyboardIndex = 0;
                        currentState = STATE_PASSWORD_INPUT;
                    } else {
                        currentState = STATE_MAIN_MENU; 
                    }
                }
                break;
                
            case STATE_PASSWORD_INPUT:
            {
                char chosenKey = keyboardGrid[keyboardIndex];
                if (chosenKey == '<') { 
                    if (enteredPassword.length() > 0) {
                        enteredPassword.remove(enteredPassword.length() - 1);
                    }
                } 
                else if (chosenKey == '_') { 
                    enteredPassword += " ";
                } 
                else if (chosenKey == '>') { 
                    currentState = STATE_CONNECTING;
                    renderInterface();
                    attemptWiFiConnection();
                    return; 
                } 
                else if (chosenKey == 'X') {
                    currentState = STATE_WIFI_LIST; 
                }
                else { 
                    enteredPassword += chosenKey;
                }
                break;
            }
                
            default:
                break;
        }
        while(digitalRead(PIN_DIAL_PUSH) == LOW);
    }

    if (inputDetected) {
        renderInterface();
    }
}