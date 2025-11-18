/**
 * FlowController.h - Water Flow Control and Monitoring
 * 
 * Manages potentiometers that simulate water flow control valves
 * and calculates flow rates for hot and cold water.
 */

#ifndef FLOW_CONTROLLER_H
#define FLOW_CONTROLLER_H

#include <Arduino.h>

class FlowController {
private:
  int coldWaterPin;
  int hotWaterPin;
  
  float coldWaterFlow;    // L/min
  float hotWaterFlow;     // L/min
  
  // Flow rate constants
  const float MIN_FLOW_RATE = 0.0;   // L/min
  const float MAX_FLOW_RATE = 16.0;  // L/min
  const int ADC_RESOLUTION = 4095;   // 12-bit ADC
  
  // Private methods
  float mapFlowRate(int adcValue);
  
public:
  FlowController(int coldPin, int hotPin);
  
  void initialize();
  void updateFlowRates();
  
  float getColdWaterFlow() const { return coldWaterFlow; }
  float getHotWaterFlow() const { return hotWaterFlow; }
  float getTotalFlow() const { return coldWaterFlow + hotWaterFlow; }
  
  bool isFlowInValidRange() const;
};

#endif
