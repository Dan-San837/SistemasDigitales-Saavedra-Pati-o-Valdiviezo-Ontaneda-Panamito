#include <Wire.h>

void setup() {
  Serial.begin(115200);
  Wire.begin(8, 9);
  Wire.setClock(100000);
}

void loop() {
  int dispositivos = 0;

  Serial.println("Escaneando I2C...");

  for (byte direccion = 1; direccion <= 126; direccion++) {
    Wire.beginTransmission(direccion);

    if (Wire.endTransmission() == 0) {
      Serial.print("Dispositivo encontrado: 0x");

      if (direccion < 16) {
        Serial.print("0");
      }

      Serial.println(direccion, HEX);
      dispositivos++;
    }
  }

  if (dispositivos == 0) {
    Serial.println("No se encontraron dispositivos");
  }

  Serial.println("--------------------");
  delay(3000);
}