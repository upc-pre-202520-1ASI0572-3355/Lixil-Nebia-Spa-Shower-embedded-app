/**
 * FlowController.cpp - Water Flow Control Implementation
 */

#include "FlowController.h"

FlowController::FlowController(int coldPin, int hotPin) {
  coldWaterPin = coldPin;
  hotWaterPin = hotPin;
  coldWaterFlow = 0.0;
  hotWaterFlow = 0.0;
}

void FlowController::initialize() {
  pinMode(coldWaterPin, INPUT);
  pinMode(hotWaterPin, INPUT);
  
  Serial.println("Initializing flow controller...");
  Serial.print("Cold water valve pin: ");
  Serial.println(coldWaterPin);
  Serial.print("Hot water valve pin: ");
  Serial.println(hotWaterPin);
  
  // Initial reading
  updateFlowRates();
}

void FlowController::updateFlowRates() {
  // Read potentiometer values
  int coldAdcValue = analogRead(coldWaterPin);
  int hotAdcValue = analogRead(hotWaterPin);
  
  // Map ADC values to flow rates
  coldWaterFlow = mapFlowRate(coldAdcValue);
  hotWaterFlow = mapFlowRate(hotAdcValue);
  
  // Ensure minimum flow threshold
  if (coldWaterFlow < 0.1) coldWaterFlow = 0.0;
  if (hotWaterFlow < 0.1) hotWaterFlow = 0.0;
}

float FlowController::mapFlowRate(int adcValue) {
  // Map 12-bit ADC value (0-4095) to flow rate (0-16 L/min)
  return (float)adcValue * MAX_FLOW_RATE / ADC_RESOLUTION;
}

bool FlowController::isFlowInValidRange() const {
  float totalFlow = getTotalFlow();
  return (totalFlow >= 4.0 && totalFlow <= 16.0);
}
