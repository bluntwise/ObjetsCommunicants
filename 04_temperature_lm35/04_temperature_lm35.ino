// Capteur de temperature LM35 (analogique, sans bibliotheque, sans resistance)
// Cablage, face plate gravee "LM35" vers soi, pattes en bas (3 cables) :
//   gauche -> 5V, milieu -> A0, droite -> GND
// ATTENTION : 5V et GND inverses = le capteur chauffe et grille. S'il chauffe, debrancher l'USB.
// Moniteur serie : 9600 baud. Valeur attendue dans une piece : ~18-25 C.

#define TEMP_PIN A0

void setup() {
  Serial.begin(9600);
}

void loop() {
  int raw = analogRead(TEMP_PIN);           // 0..1023
  float voltage = raw * (5.0 / 1023.0);     // en volts
  float tempC = voltage * 100.0;            // LM35 : 10 mV/°C

  Serial.print("Temperature : ");
  Serial.print(tempC, 1);
  Serial.println(" C");

  delay(1000);
}
