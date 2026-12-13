// HC-05 : lire nom, PIN et adresse sans bouton (mini mode AT)
// Cablage : comme 05_bluetooth_communication + EN <- D9 via pont diviseur 1k/2k.
// Le module demarre en mode normal, puis D9 met EN a 5V le temps des questions.
// Si les reponses sont vides : utiliser 07_hc05_configuration (mode AT complet).
// Moniteur serie : 9600 baud.

#include <SoftwareSerial.h>

#define RxD 10
#define TxD 11
#define EN_PIN 9   // broche EN (KEY) du HC-05

SoftwareSerial BTSerie(RxD, TxD);

String askAT(const char* cmd) {
  BTSerie.print(cmd);
  BTSerie.print("\r\n");
  String rep = "";
  unsigned long t = millis();
  while (millis() - t < 1000) {
    while (BTSerie.available()) rep += (char)BTSerie.read();
  }
  rep.trim();
  return rep;
}

void setup() {
  Serial.begin(9600);
  pinMode(EN_PIN, OUTPUT);
  digitalWrite(EN_PIN, LOW);

  BTSerie.begin(9600);      // vitesse du mode normal
  delay(1000);              // laisse le module démarrer

  digitalWrite(EN_PIN, HIGH);   // active le mini mode AT
  delay(200);
  Serial.print("AT        : "); Serial.println(askAT("AT"));
  Serial.print("Nom       : "); Serial.println(askAT("AT+NAME?"));
  Serial.print("PIN       : "); Serial.println(askAT("AT+PSWD?"));
  Serial.print("Adresse   : "); Serial.println(askAT("AT+ADDR?"));
  digitalWrite(EN_PIN, LOW);    // retour au mode normal

  Serial.println("Mode normal, pret pour le Bluetooth");
}

void loop() {
  if (BTSerie.available()) Serial.write(BTSerie.read());
  if (Serial.available()) BTSerie.write(Serial.read());
}
