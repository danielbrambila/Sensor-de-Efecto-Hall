#include <Arduino.h>

const int pinHall = 27; // Pin D27 en la ESP32 (conectado al pin 3 derecho del 41F)
const int pinLed = 25;   // LED azul integrado en la ESP32

int estadoAnterior = HIGH;

void setup() {
  Serial.begin(115200);
  pinMode(pinHall, INPUT_PULLUP); // Resistencia pull-up interna (segura a 3.3V)
  pinMode(pinLed, OUTPUT);
  digitalWrite(pinLed, LOW);

  Serial.println("Sensor 41F listo. Acerca un polo del iman y luego el opuesto...");
}

void loop() {
  int estadoActual = digitalRead(pinHall);

  if (estadoActual == LOW && estadoAnterior == HIGH) {
    Serial.println(">>> ACTIVADO (Polo 1 detectado) <<<");
    digitalWrite(pinLed, HIGH);
  }
  else if (estadoActual == HIGH && estadoAnterior == LOW) {
    Serial.println("--- DESACTIVADO (Polo opuesto detectado) ---");
    digitalWrite(pinLed, LOW);
  }

  estadoAnterior = estadoActual;
  delay(20);
}