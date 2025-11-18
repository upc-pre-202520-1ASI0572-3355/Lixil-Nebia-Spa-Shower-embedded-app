/**
 * Device.h - Main Device Controller Header
 * 
 * Defines the main Device class that orchestrates all shower components
 * and manages the overall system state and behavior.
 */

#ifndef DEVICE_H
#define DEVICE_H

#include "TemperatureSensor.h"
#include "FlowController.h"
#include "DisplayManager.h"
#include "WaterMixer.h"
#include <WiFi.h>

// Device operational states
enum DeviceState {
  INACTIVE,
  WARM_UP,
  ACTIVE
};

class Device {
private:
  // Component instances
  TemperatureSensor* coldWaterSensor;
  TemperatureSensor* hotWaterSensor;
  FlowController* flowController;
  DisplayManager* display;
  WaterMixer* waterMixer;
  
  // Device state management
  DeviceState currentState;
  unsigned long lastUpdateTime;
  unsigned long stateChangeTime;
  
  // System parameters
  float mixedTemperature;
  float totalFlowRate;
  bool systemReady;
  
  // WiFi configuration
  const char* ssid = "Wokwi-GUEST";
  const char* password = "";
  
  // Private methods
  void updateSensors();
  void updateState();
  void updateDisplay();
  void connectWiFi();
  String getStateString();
  
public:
  Device();
  ~Device();
  
  void initialize();
  void update();
  
  // Getters for system status
  DeviceState getCurrentState() const { return currentState; }
  float getMixedTemperature() const { return mixedTemperature; }
  float getTotalFlowRate() const { return totalFlowRate; }
  bool isSystemReady() const { return systemReady; }
};

#endif
