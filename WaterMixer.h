/**
 * WaterMixer.h - Water Temperature Mixing Calculations
 * 
 * Implements the water mixing formula to calculate the final
 * temperature based on hot and cold water temperatures and flow rates.
 */

#ifndef WATER_MIXER_H
#define WATER_MIXER_H

#include <Arduino.h>

class WaterMixer {
private:
  // Mixing calculation parameters
  float lastMixedTemperature;
  bool validMixture;
  
public:
  WaterMixer();
  
  float calculateMixedTemperature(float coldTemp, float hotTemp, 
                                  float coldFlow, float hotFlow);
  
  bool isValidMixture() const { return validMixture; }
  float getLastMixedTemperature() const { return lastMixedTemperature; }
  
  // Utility methods
  bool isTemperatureInComfortRange(float temp) const;
  String getTemperatureCategory(float temp) const;
};

#endif
