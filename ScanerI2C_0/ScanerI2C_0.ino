/*
Программа сканера шины I2C
Дисплей подключён по адресу 0x3C
*/

#include <Wire.h>

void setup() {
  //Wire.begin(5, 6); // SDA, SCL - version super mini inner display
  Wire.begin(8, 9); // SDA, SCL - version super mini external display
  Serial.begin(115200);
  Serial.println("I2C Scanner");
}

void scanI2C() {
  byte error, address;
  int nDevices = 0;
  
  Serial.println("Scanning...");
  
  for(address = 1; address < 127; address++ ) {
    Wire.beginTransmission(address);
    error = Wire.endTransmission();
    
    if (error == 0) {
      Serial.print("I2C device found at 0x");
      if (address < 16) Serial.print("0");
      Serial.print(address, HEX);
      Serial.println(" !");
      nDevices++;
    }
  }
  
  if (nDevices == 0) {
    Serial.println("No I2C devices found");
  }
}

void loop() {
  scanI2C();
  delay(5000);
}