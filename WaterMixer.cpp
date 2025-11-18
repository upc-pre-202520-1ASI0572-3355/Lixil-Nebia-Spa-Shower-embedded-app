/**
 * WaterMixer.cpp - Water Temperature Mixing Implementation
 * 
 * Uses the formula: T_mix = (Q_hot * T_hot + Q_cold * T_cold) / (Q_hot + Q_cold)
 */

#include "WaterMixer.h"

WaterMixer::WaterMixer() {
  lastMixedTemperature = 0.0;
  validMixture = false;
}

float WaterMixer::calculateMixedTemperature(float coldTemp, float hotTemp, 
                                            float coldFlow, float hotFlow) {
  // Check for valid inputs
  if (coldFlow < 0 || hotFlow < 0) {
    validMixture = false;
    return 0.0;
  }
  
  float totalFlow = coldFlow + hotFlow;
  
  // If no flow, return ambient temperature
  if (totalFlow < 0.01) {
    validMixture = false;
    lastMixedTemperature = 20.0; // Assume room temperature
    return lastMixedTemperature;
  }
  
  // Apply mixing formula: T_mix = (Q_hot * T_hot + Q_cold * T_cold) / (Q_hot + Q_cold)
  lastMixedTemperature = (hotFlow * hotTemp + coldFlow * coldTemp) / totalFlow;
  
  validMixture = true;
  
  // Log the calculation for debugging
  if (totalFlow > 0.5) { // Only log when there's significant flow
    Serial.print("Water mixing: Cold(");
    Serial.print(coldTemp, 1);
    Serial.print("°C @ ");
    Serial.print(coldFlow, 1);
    Serial.print("L/m) + Hot(");
    Serial.print(hotTemp, 1);
    Serial.print("°C @ ");
    Serial.print(hotFlow, 1);
    Serial.print("L/m) = Mixed(");
    Serial.print(lastMixedTemperature, 1);
    Serial.println("°C)");
  }
  
  return lastMixedTemperature;
}

bool WaterMixer::isTemperatureInComfortRange(float temp) const {
  // Comfortable shower temperature range: 37°C to 42°C
  return (temp >= 37.0 && temp <= 42.0);
}

String WaterMixer::getTemperatureCategory(float temp) const {
  if (temp < 20.0) return "Cold";
  else if (temp < 30.0) return "Cool";
  else if (temp < 37.0) return "Warm";
  else if (temp <= 42.0) return "Comfort";
  else if (temp <= 50.0) return "Hot";
  else return "Very Hot";
}
