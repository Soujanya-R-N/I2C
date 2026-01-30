#include <Wire.h>

const char msg[] = "Hello World";
const byte slaveAddress = 8;

void setup() {
  Wire.begin();        
  Serial.begin(115200);
}

void loop() {
  Wire.beginTransmission(slaveAddress);
  Wire.write((uint8_t*)msg, sizeof(msg)-1);
  Wire.endTransmission();

  Serial.println("Sent: Hello World");
  delay(2000);
}
