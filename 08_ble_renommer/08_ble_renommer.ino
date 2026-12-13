// Module BLE HM-10 / AT-09 / BT05 : changer le nom
// Broches : STATE, VCC, GND, TXD, RXD, BRK (pas de EN, pas de bouton).
// Cablage : STATE -> rien, VCC -> 5V, GND -> GND, TXD -> D10,
//           RXD <- D11 via pont diviseur 1k/2k, BRK -> rien.
// Le module accepte les commandes AT tant qu'aucun telephone n'y est connecte (LED qui clignote).
// Resultat attendu : AT -> OK, AT+NAMEWILLIAM -> OK+Set:WILLIAM, AT+RESET -> OK+RESET
// Remise en configuration d'usine : remplacer "AT+NAMEWILLIAM" par "AT+RENEW".
// Moniteur serie : 9600 baud.

#include <SoftwareSerial.h>

SoftwareSerial BTSerie(10, 11);  // RX, TX

void envoie(const char* cmd) {
  BTSerie.print(cmd);
  BTSerie.print("\r\n");
  Serial.print(cmd); Serial.print("  ->  ");
  unsigned long t = millis();
  while (millis() - t < 1500) {
    while (BTSerie.available()) Serial.write(BTSerie.read());
  }
  Serial.println();
}

void setup() {
  Serial.begin(9600);
  BTSerie.begin(9600);   // vitesse par defaut des modules BLE BT05 / AT-09
  delay(1000);

  envoie("AT");
  envoie("AT+NAMEWILLIAM");   // pas de "=" sur ces modules
  envoie("AT+NAME");          // relit le nom (pas supporte par tous les clones)
  envoie("AT+RESET");         // redemarre le module avec le nouveau nom
}

void loop() {}
