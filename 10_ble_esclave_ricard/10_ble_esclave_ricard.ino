// Carte RICARD : module BLE (HM-10 / AT-09 / BT05) en ESCLAVE, qui recoit les messages de WILLIAM.
// Cablage Uno : STATE -> rien, VCC -> 5V, GND -> GND, TXD -> D10,
//               RXD <- D11 via pont diviseur 1k/2k, BRK -> rien.
// Cablage Due : STATE -> rien, VCC -> 5V, GND -> GND, TXD -> 19 (RX1),
//               RXD <- 18 (TX1) en direct (Due = 3,3 V, pas de pont diviseur), BRK -> rien.
// Due : marche avec le port USB "Programming" ou "Native" (affichage sur les deux).
// Au demarrage : renomme le module en RICARD, le met en esclave et lit son ADRESSE.
// L'adresse est reaffichee toutes les 5 s tant qu'aucun message n'est recu.
// -> Copier cette adresse dans RICARD_MAC de 11_ble_maitre_william.
// Aucun telephone ne doit etre connecte au module pendant le demarrage.
// Moniteur serie : 9600 baud.

#if defined(ARDUINO_ARCH_AVR)
  // Uno : liaison serie logicielle sur D10 (RX) / D11 (TX)
  #include <SoftwareSerial.h>
  SoftwareSerial BTSerie(10, 11);  // RX, TX
  #define Console Serial
#else
  // Due : liaison serie materielle Serial1 sur 19 (RX1) / 18 (TX1)
  #define BTSerie Serial1
  // Affichage sur le port Programming (Serial) ET le port Native (SerialUSB)
  class DoubleSortie : public Print {
  public:
    size_t write(uint8_t c) {
      Serial.write(c);
      SerialUSB.write(c);
      return 1;
    }
  };
  DoubleSortie Console;
#endif

String ligne = "";
String adresse = "";
bool messageRecu = false;
unsigned long dernierRappel = 0;

String envoie(const String& cmd, unsigned long attente = 1500) {
  BTSerie.print(cmd);
  BTSerie.print("\r\n");
  String rep = "";
  unsigned long t = millis();
  while (millis() - t < attente) {
    while (BTSerie.available()) rep += (char)BTSerie.read();
  }
  rep.trim();
  Console.print(cmd); Console.print("  ->  ");
  Console.println(rep.length() ? rep : "(rien)");
  return rep;
}

void setup() {
  Serial.begin(9600);
#if !defined(ARDUINO_ARCH_AVR)
  SerialUSB.begin(9600);
#endif
  BTSerie.begin(9600);
  delay(2000);

  Console.println("=== Configuration de RICARD (esclave) ===");
  envoie("AT");
  envoie("AT+NAMERICARD");
  envoie("AT+ROLE0");                    // esclave
  String a1 = envoie("AT+ADDR?");        // adresse (firmware HM-10)
  String a2 = envoie("AT+LADDR");        // adresse (firmware BT05 / AT-09)
  envoie("AT+RESET");
  delay(1000);

  adresse = a1.length() ? a1 : a2;
  Console.println("RICARD pret, en attente des messages de WILLIAM...");
}

void loop() {
  // Rappel de l'adresse toutes les 5 s, tant que rien n'est recu
  if (!messageRecu && millis() - dernierRappel >= 5000) {
    dernierRappel = millis();
    Console.print("Adresse de RICARD : ");
    Console.println(adresse.length() ? adresse : "(non lue)");
  }

  while (BTSerie.available()) {
    char c = BTSerie.read();
    if (c == '\n') {
      ligne.trim();
      if (ligne.length()) {
        messageRecu = true;
        Console.print("RICARD a recu : ");
        Console.println(ligne);
      }
      ligne = "";
    } else {
      ligne += c;
    }
  }
}