#include <Wire.h>

#define I2C_SLAVE_ADDR 0x08  // Slave Address

char buffer[32];
volatile byte bufIndex = 0;

void setup() {
  Serial.begin(115200);

  // For ESP32-S3 we MUST specify SDA + SCL pins
  Wire.begin(I2C_SLAVE_ADDR, 8, 9, 400000); // SDA = 8 , SCL = 9

  Wire.onReceive(receiveEvent);

  Serial.println("ESP32-S3 Slave Ready...");
}

void loop() {
  // Nothing here
}

void receiveEvent(int numBytes) {
  bufIndex = 0;

  while (Wire.available() && bufIndex < sizeof(buffer) - 1) {
    buffer[bufIndex++] = Wire.read();
  }

  buffer[bufIndex] = '\0';   // Null terminate

  Serial.print("Received: ");
  Serial.println(buffer);
}
