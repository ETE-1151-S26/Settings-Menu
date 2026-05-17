#include <Arduino.h>
#include "system_state.hpp"
#include "pinDefinitions.hpp"

void setup() {
    Serial.begin(115200);
    
    // initialize the dial on the side of the microcontroller for user input
    pinMode(PIN_DIAL_UP, INPUT_PULLUP);
    pinMode(PIN_DIAL_DOWN, INPUT_PULLUP);
    pinMode(PIN_DIAL_PUSH, INPUT_PULLUP);

    // code that turns on the display and sets it up for use
    display.init(115200, true, 50, false);
    display.setRotation(1); 
    display.setTextColor(GxEPD_BLACK);
    
    // synchronizes the time with the time in california
    configTzTime("PST8PDT,M3.2.0,M11.1.0", "pool.ntp.org");
    
    // draws the initial interface on the display
    renderInterface();
}

void loop() {
    handleNavigation();
    updateClock();
}