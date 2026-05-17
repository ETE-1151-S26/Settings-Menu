#include "system_state.hpp"
#include "pinDefinitions.hpp"
#include <WiFi.h>
#include <time.h>

GxEPD2_BW<GxEPD2_213_B74, GxEPD2_213_B74::HEIGHT> display(GxEPD2_213_B74(EPD_CS, EPD_DC, EPD_RST, EPD_BUSY));

AppState currentState = STATE_MAIN_MENU;
int screenRefreshSeconds = 60;
int mainSelection = 0;
unsigned long lastDisplayUpdate = 0;

int discoveredWiFiCount = 0;
String availableNetworks[MAX_WIFI_COUNT];
int selectedWiFiIndex = 0;
String selectedSSID = "";
String enteredPassword = "";

const char keyboardGrid[] = {
    'A','B','C','D','E','F','G','H','I','J',
    'K','L','M','N','O','P','Q','R','S','T',
    'U','V','W','X','Y','Z','1','2','3','4',
    '5','6','7','8','9','0','_','<','>','X'
};
const int KEYBOARD_SIZE = sizeof(keyboardGrid);
int keyboardIndex = 0;

String getFormattedTime() {
    struct tm timeinfo;
    if (!getLocalTime(&timeinfo)) {
        return "--:--"; 
    }
    char timeStr[16]; 
    strftime(timeStr, sizeof(timeStr), "%H:%M", &timeinfo);
    return String(timeStr);
}

void renderInterface() {
    display.setFullWindow();
    display.firstPage();
    do {
        display.fillScreen(GxEPD_WHITE);
        
        // Header Render Section
        display.setTextSize(1);
        display.setCursor(5, 5);
        display.print("Elecrow Dial-OS");
        display.setCursor(210, 5);
        display.print(getFormattedTime());
        display.drawFastHLine(0, 18, 250, GxEPD_BLACK);

        switch(currentState) {
            case STATE_MAIN_MENU:
                display.setCursor(10, 30);
                display.print(mainSelection == 0 ? "> 1. Refresh Rate" : "  1. Refresh Rate");
                display.setCursor(25, 45);
                display.print("Current: " + String(screenRefreshSeconds) + "s");

                display.setCursor(10, 70);
                display.print(mainSelection == 1 ? "> 2. Connect WiFi" : "  2. Connect WiFi");
                display.setCursor(25, 85);
                display.print(WiFi.status() == WL_CONNECTED ? "Connected: " + WiFi.SSID() : "Status: Disconnected");
                break;

            case STATE_REFRESH_SUBMENU:
                display.setCursor(10, 30);
                display.print("[Adjust Refresh Timing]");
                display.setCursor(15, 55);
                display.print("-> Variable Value: " + String(screenRefreshSeconds) + " seconds");
                display.setCursor(15, 85);
                display.print("Roll DIAL to adjust | PUSH click to save");
                break;
                
            case STATE_WIFI_LIST:
                display.setCursor(10, 25);
                display.print("[Select WiFi Network Target]");
                
                if (discoveredWiFiCount == 0) {
                    display.setCursor(15, 60);
                    display.print("No Networks Found or Scanning...");
                    display.setCursor(15, 85);
                    display.print("> [Back to Menu]");
                } else {
                    for (int i = 0; i < discoveredWiFiCount; i++) {
                        display.setCursor(15, 45 + (i * 20));
                        display.print(selectedWiFiIndex == i ? "> " : "  ");
                        display.print(availableNetworks[i]);
                    }
                    display.setCursor(15, 45 + (discoveredWiFiCount * 20));
                    display.print(selectedWiFiIndex == discoveredWiFiCount ? "> [Back to Menu]" : "  [Back to Menu]");
                }
                break;
                
            case STATE_PASSWORD_INPUT:
                display.setCursor(5, 22);
                display.print("SSID: " + selectedSSID);
                display.setCursor(5, 37);
                display.print("Pass: " + enteredPassword + "|");
                display.drawFastHLine(0, 50, 250, GxEPD_BLACK);

                for (int i = 0; i < KEYBOARD_SIZE; i++) {
                    int col = i % 10;
                    int row = i / 10;
                    int x = 8 + (col * 24);
                    int y = 60 + (row * 16);

                    if (keyboardIndex == i) {
                        display.fillRect(x - 2, y - 2, 18, 14, GxEPD_BLACK);
                        display.setTextColor(GxEPD_WHITE);
                    } else {
                        display.setTextColor(GxEPD_BLACK);
                    }

                    display.setCursor(x, y);
                    if (keyboardGrid[i] == '<') display.print("<-");
                    else if (keyboardGrid[i] == '_') display.print("__");
                    else if (keyboardGrid[i] == '>') display.print("OK");
                    else if (keyboardGrid[i] == 'X') display.print("EX");
                    else display.print(keyboardGrid[i]);
                }
                display.setTextColor(GxEPD_BLACK);
                break;
                
            case STATE_CONNECTING:
                display.setCursor(30, 60);
                display.print("Connecting to network...");
                display.setCursor(30, 80);
                display.print(selectedSSID);
                break;
        }
    } while (display.nextPage());
}