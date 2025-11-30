// Простой пример мигания светодиодом

#define LED_PIN 8  // или 2, 7, 12 - зависит от платы
#define DWELL 1000

void setup() {
  pinMode(LED_PIN, OUTPUT); // Встроенный светодиод
  Serial.begin(115200);
  Serial.println("ESP32-C3 Started!");
}

void loop() {
  digitalWrite(LED_PIN, HIGH); // Включить светодиод
  Serial.println("LED ON");
  delay(DWELL);
  
  digitalWrite(LED_PIN, LOW);  // Выключить светодиод
  Serial.println("LED OFF");
  delay(DWELL);
}