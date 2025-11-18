/**
 * TemperatureSensor.cpp - DHT22 Temperature Sensor Implementation
 */

#include "TemperatureSensor.h"

TemperatureSensor::TemperatureSensor(int sensorPin, String name) {
  pin = sensorPin;
  sensorName = name;
  currentTemperature = 0.0;
  lastReadTime = 0;
  isValidReading = false;
  
  // Set default temperature ranges based on sensor type
  if (name.indexOf("Cold") >= 0) {
    minValidTemp = 1.0;   // Cold water: 1°C to 20°C
    maxValidTemp = 20.0;
  } else {
    minValidTemp = 55.0;  // Hot water: 55°C to 65°C
    maxValidTemp = 65.0;
  }
  
  dht = new DHT(pin, DHT_TYPE);
}

TemperatureSensor::~TemperatureSensor() {
  delete dht;
}

void TemperatureSensor::initialize() {
  dht->begin();
  Serial.print("Initializing ");
  Serial.print(sensorName);
  Serial.print(" temperature sensor on pin ");
  Serial.println(pin);
  
  // Initial reading
  delay(2000);  // DHT22 needs time to stabilize
  readTemperature();
}

bool TemperatureSensor::readTemperature() {
  unsigned long currentTime = millis();
  
  // DHT22 should not be read more frequently than every 2 seconds
  if (currentTime - lastReadTime < 2000) {
    return isValidReading;
  }
  
  float temp = dht->readTemperature();
  lastReadTime = currentTime;
  
  if (isnan(temp)) {
    isValidReading = false;
    Serial.print("Failed to read from ");
    Serial.print(sensorName);
    Serial.println(" sensor!");
    return false;
  }
  
  currentTemperature = temp;
  isValidReading = true;
  
  return true;
}

void TemperatureSensor::setTemperatureRange(float minTemp, float maxTemp) {
  minValidTemp = minTemp;
  maxValidTemp = maxTemp;
}

bool TemperatureSensor::isInValidRange() const {
  return (currentTemperature >= minValidTemp && currentTemperature <= maxValidTemp);
}
