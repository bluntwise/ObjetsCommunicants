// Bouton poussoir qui allume la LED
// Cablage (pas de resistance grace a INPUT_PULLUP) :
//   une patte du bouton -> broche 2
//   la patte opposee en diagonale -> GND

#define LED_PIN 13
#define BUTTON_PIN 2

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);  // résistance interne : relâché = HIGH, appuyé = LOW
}

void loop() {
  if (digitalRead(BUTTON_PIN) == LOW) {
    digitalWrite(LED_PIN, HIGH);  // bouton appuyé : LED allumée
  } else {
    digitalWrite(LED_PIN, LOW);   // bouton relâché : LED éteinte
  }
}
