/**
 * DisplayManager.h - LCD Display Management
 * 
 * Manages the 16x2 I2C LCD display for showing system status,
 * temperature, flow rate, and operational state.
 */

#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#include <LiquidCrystal_I2C.h>
#include <Arduino.h>

class DisplayManager {
private:
  LiquidCrystal_I2C* lcd;
  int sdaPin;
  int sclPin;
  
  // Display update management
  unsigned long lastDisplayUpdate;
  const unsigned long DISPLAY_UPDATE_INTERVAL = 1000; // 1 second
  
  // Display formatting
  void formatTemperature(float temp, char* buffer);
  void formatFlowRate(float flow, char* buffer);
  
public:
  DisplayManager(int sda, int scl);
  ~DisplayManager();
  
  void initialize();
  void updateDisplay(float temperature, float flowRate, String state);
  void showWelcomeMessage();
  void showErrorMessage(String error);
  void clearDisplay();
};

#endif
