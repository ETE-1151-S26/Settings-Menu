#ifndef SYSTEM_STATE_HPP
#define SYSTEM_STATE_HPP

#include <Arduino.h>
#include <GxEPD2_BW.h>

// layout conficuration for the state machine
enum AppState { STATE_MAIN_MENU, STATE_REFRESH_SUBMENU, STATE_WIFI_LIST, STATE_PASSWORD_INPUT, STATE_CONNECTING };
extern AppState currentState;

// system state variables
extern int screenRefreshSeconds;
extern int mainSelection;
extern unsigned long lastDisplayUpdate;

// variables, strings, and constants for the wifi
extern int discoveredWiFiCount;
const int MAX_WIFI_COUNT = 15;
extern String availableNetworks[MAX_WIFI_COUNT];
extern int selectedWiFiIndex;
extern String selectedSSID;
extern String enteredPassword;

// variables for the on-screen keyboard
extern const char keyboardGrid[];
extern const int KEYBOARD_SIZE;
extern int keyboardIndex;

// peripheral display reference
extern GxEPD2_BW<GxEPD2_213_B74, GxEPD2_213_B74::HEIGHT> display;

// key functions for the system
void renderInterface();
void handleNavigation();
void updateClock();
String getFormattedTime();
void attemptWiFiConnection();
void scanLocalNetworks();

#endif // SYSTEM_STATE_HPP