// Potentiometre qui regle la luminosite de la LED
// Cablage potentiometre :
//   patte gauche -> 5V, patte milieu -> A0, patte droite -> GND
//   (5V et GND uniquement sur les pattes exterieures, sinon court-circuit en bout de course)
// Cablage LED : broche 9 -> resistance 220 Ohm -> patte longue (+), patte courte (-) -> GND
//   (broche 9 = PWM ~ ; la broche 13 ne l'est pas sur Uno)
// Moniteur serie : 9600 baud.

#define POT_PIN A0
#define LED_PIN 9   // broche PWM (~)

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int potValue = analogRead(POT_PIN);              // 0..1023
  int brightness = map(potValue, 0, 1023, 0, 255); // 0..255 pour le PWM

  analogWrite(LED_PIN, brightness);

  Serial.print("Potentiometre : ");
  Serial.print(potValue);
  Serial.print("  Luminosite : ");
  Serial.println(brightness);

  delay(100);
}
