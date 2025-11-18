/**
 * TemperatureSensor.h - DHT22 Temperature Sensor Handler
 * 
 * Manages DHT22 temperature sensors for hot and cold water monitoring.
 */

#ifndef TEMPERATURE_SENSOR_H
#define TEMPERATURE_SENSOR_H

#include <DHT.h>
#include <Arduino.h>

#define DHT_TYPE DHT22

class TemperatureSensor {
private:
  DHT* dht;
  int pin;
  String sensorName;
  float currentTemperature;
  float minValidTemp;
  float maxValidTemp;
  unsigned long lastReadTime;
  bool isValidReading;
  
public:
  TemperatureSensor(int sensorPin, String name);
  ~TemperatureSensor();
  
  void initialize();
  bool readTemperature();
  float getTemperature() const { return currentTemperature; }
  bool isValid() const { return isValidReading; }
  String getName() const { return sensorName; }
  
  // Temperature range validation
  void setTemperatureRange(float minTemp, float maxTemp);
  bool isInValidRange() const;
};

#endif
