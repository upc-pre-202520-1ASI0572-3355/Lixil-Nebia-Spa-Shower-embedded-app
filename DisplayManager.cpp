/**
 * DisplayManager.cpp - LCD Display Management Implementation
 */

#include "DisplayManager.h"
#include <Wire.h>

DisplayManager::DisplayManager(int sda, int scl) {
  sdaPin = sda;
  sclPin = scl;
  lastDisplayUpdate = 0;
  
  // Initialize I2C LCD (address 0x27, 16 columns, 2 rows)
  lcd = new LiquidCrystal_I2C(0x27, 16, 2);
}

DisplayManager::~DisplayManager() {
  delete lcd;
}

void DisplayManager::initialize() {
  // Initialize I2C communication
  Wire.begin(sdaPin, sclPin);
  
  // Initialize LCD
  lcd->init();
  lcd->backlight();
  
  Serial.println("Display manager initialized.");
  
  // Show welcome message
  showWelcomeMessage();
  delay(3000);
  clearDisplay();
}

void DisplayManager::updateDisplay(float temperature, float flowRate, String state) {
  unsigned long currentTime = millis();
  
  // Update display at specified interval
  if (currentTime - lastDisplayUpdate >= DISPLAY_UPDATE_INTERVAL) {
    char tempBuffer[10];
    char flowBuffer[10];
    
    formatTemperature(temperature, tempBuffer);
    formatFlowRate(flowRate, flowBuffer);
    
    // Clear display
    lcd->clear();
    
    // Line 1: Temperature and Flow
    lcd->setCursor(0, 0);
    lcd->print(tempBuffer);
    lcd->print(" ");
    lcd->print(flowBuffer);
    
    // Line 2: State
    lcd->setCursor(0, 1);
    lcd->print("State: ");
    lcd->print(state);
    
    lastDisplayUpdate = currentTime;
  }
}

void DisplayManager::showWelcomeMessage() {
  lcd->clear();
  lcd->setCursor(0, 0);
  lcd->print("Lixil Nebia Spa");
  lcd->setCursor(0, 1);
  lcd->print("Shower Ready");
}

void DisplayManager::showErrorMessage(String error) {
  lcd->clear();
  lcd->setCursor(0, 0);
  lcd->print("ERROR:");
  lcd->setCursor(0, 1);
  lcd->print(error.substring(0, 16)); // Limit to 16 characters
}

void DisplayManager::clearDisplay() {
  lcd->clear();
}

void DisplayManager::formatTemperature(float temp, char* buffer) {
  if (temp < 10.0) {
    sprintf(buffer, "%.1fC", temp);
  } else {
    sprintf(buffer, "%.0fC", temp);
  }
}

void DisplayManager::formatFlowRate(float flow, char* buffer) {
  if (flow < 10.0) {
    sprintf(buffer, "%.1fL/m", flow);
  } else {
    sprintf(buffer, "%.0fL/m", flow);
  }
}
