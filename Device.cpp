/**
 * Device.cpp - Main Device Controller Implementation
 * 
 * Implements the main Device class functionality including state management,
 * sensor coordination, and system orchestration.
 */

#include "Device.h"

Device::Device() {
  currentState = INACTIVE;
  lastUpdateTime = 0;
  stateChangeTime = 0;
  mixedTemperature = 0.0;
  totalFlowRate = 0.0;
  systemReady = false;
}

Device::~Device() {
  delete coldWaterSensor;
  delete hotWaterSensor;
  delete flowController;
  delete display;
  delete waterMixer;
}

void Device::initialize() {
  Serial.println("Initializing Lixil Nebia Spa Shower components...");
  
  // Initialize all components
  coldWaterSensor = new TemperatureSensor(4, "Cold Water");  // DHT22 on pin 4
  hotWaterSensor = new TemperatureSensor(2, "Hot Water");    // DHT22 on pin 2
  flowController = new FlowController(34, 35);               // Potentiometers on pins 34, 35
  display = new DisplayManager(21, 22);                      // I2C pins SDA=21, SCL=22
  waterMixer = new WaterMixer();
  
  // Initialize components
  coldWaterSensor->initialize();
  hotWaterSensor->initialize();
  flowController->initialize();
  display->initialize();
  
  // Connect to WiFi
  connectWiFi();
  
  // Set initial state
  currentState = INACTIVE;
  stateChangeTime = millis();
  systemReady = true;
  
  Serial.println("All components initialized successfully.");
}

void Device::update() {
  if (!systemReady) return;
  
  unsigned long currentTime = millis();
  
  // Update sensors every 500ms
  if (currentTime - lastUpdateTime >= 500) {
    updateSensors();
    updateState();
    updateDisplay();
    lastUpdateTime = currentTime;
  }
}

void Device::updateSensors() {
  // Read temperature sensors
  coldWaterSensor->readTemperature();
  hotWaterSensor->readTemperature();
  
  // Read flow rates from potentiometers
  flowController->updateFlowRates();
  
  // Calculate mixed temperature and total flow
  float coldTemp = coldWaterSensor->getTemperature();
  float hotTemp = hotWaterSensor->getTemperature();
  float coldFlow = flowController->getColdWaterFlow();
  float hotFlow = flowController->getHotWaterFlow();
  
  mixedTemperature = waterMixer->calculateMixedTemperature(
    coldTemp, hotTemp, coldFlow, hotFlow
  );
  totalFlowRate = coldFlow + hotFlow;
}

void Device::updateState() {
  unsigned long currentTime = millis();
  unsigned long timeInState = currentTime - stateChangeTime;
  
  switch (currentState) {
    case INACTIVE:
      // Transition to WARM_UP if flow is detected
      if (totalFlowRate > 0.5) {  // Minimum flow threshold
        currentState = WARM_UP;
        stateChangeTime = currentTime;
        Serial.println("State changed: INACTIVE -> WARM_UP");
      }
      break;
      
    case WARM_UP:
      // Transition to ACTIVE after 3 seconds or when temperature is stable
      if (timeInState > 3000 || (mixedTemperature > 25.0 && totalFlowRate > 2.0)) {
        currentState = ACTIVE;
        stateChangeTime = currentTime;
        Serial.println("State changed: WARM_UP -> ACTIVE");
      }
      // Return to INACTIVE if no flow
      else if (totalFlowRate < 0.5) {
        currentState = INACTIVE;
        stateChangeTime = currentTime;
        Serial.println("State changed: WARM_UP -> INACTIVE");
      }
      break;
      
    case ACTIVE:
      // Return to INACTIVE if no flow for more than 2 seconds
      if (totalFlowRate < 0.5 && timeInState > 2000) {
        currentState = INACTIVE;
        stateChangeTime = currentTime;
        Serial.println("State changed: ACTIVE -> INACTIVE");
      }
      break;
  }
}

void Device::updateDisplay() {
  display->updateDisplay(
    mixedTemperature,
    totalFlowRate,
    getStateString()
  );
}

void Device::connectWiFi() {
  Serial.print("Connecting to WiFi network: ");
  Serial.println(ssid);
  
  WiFi.begin(ssid, password);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println();
    Serial.println("WiFi connected successfully!");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println();
    Serial.println("WiFi connection failed. Continuing without network.");
  }
}

String Device::getStateString() {
  switch (currentState) {
    case INACTIVE: return "Inactive";
    case WARM_UP: return "Warm-Up";
    case ACTIVE: return "Active";
    default: return "Unknown";
  }
}
