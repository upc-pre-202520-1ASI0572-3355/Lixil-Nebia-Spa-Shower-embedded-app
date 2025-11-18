#include "Device.h"

// Global device instance
Device* showerDevice;

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  // Display company information
  Serial.println("========================================");
  Serial.println("    LIXIL GROUP");
  Serial.println("    Smart Water Solutions Division");
  Serial.println("    Nebia Spa Shower Controller v1.0");
  Serial.println("========================================");
  Serial.println("Developer: David Vera O.");
  Serial.println("Team: Lixil IoT Development Team");
  Serial.println("========================================");
  Serial.println();
  
  // Initialize the shower device
  showerDevice = new Device();
  showerDevice->initialize();
  
  Serial.println("Device initialization completed.");
  Serial.println("Starting main operation loop...");
  Serial.println();
}

void loop() {
  // Execute main device operation cycle
  showerDevice->update();
  
  // Small delay to prevent overwhelming the system
  delay(100);
}
