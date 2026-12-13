// LED qui clignote
// Cablage : aucun, LED integree "L" (broche 13).
// LED externe : broche 13 -> resistance 220 Ohm -> patte longue (+), patte courte (-) -> GND.

#define LED_PIN 13

void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  digitalWrite(LED_PIN, HIGH);
  delay(1000);
  digitalWrite(LED_PIN, LOW);
  delay(1000);
}
