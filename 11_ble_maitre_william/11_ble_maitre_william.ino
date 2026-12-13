// Carte WILLIAM : module BLE (HM-10 / AT-09 / BT05) en MAITRE.
// Se connecte a RICARD, puis lui envoie un message toutes les 2 s
// (et tout ce qui est tape dans le Moniteur serie).
// Cablage Uno : STATE -> rien, VCC -> 5V, GND -> GND, TXD -> D10,
//               RXD <- D11 via pont diviseur 1k/2k, BRK -> rien.
// Cablage Due : STATE -> rien, VCC -> 5V, GND -> GND, TXD -> 19 (RX1),
//               RXD <- 18 (TX1) en direct (Due = 3,3 V, pas de pont diviseur), BRK -> rien.
// AVANT : lancer 10_ble_esclave_ricard sur l'autre carte et recopier son adresse ci-dessous.
// Aucun telephone ne doit etre connecte aux modules.
// Moniteur serie : 9600 baud.

#define RICARD_MAC "84C692B654C7"   // adresse de RICARD (AT+ADDR?), 12 caracteres, sans ":"

#if defined(ARDUINO_ARCH_AVR)
  // Uno : liaison serie logicielle sur D10 (RX) / D11 (TX)
  #include <SoftwareSerial.h>
  SoftwareSerial BTSerie(10, 11);  // RX, TX
#else
  // Due : liaison serie materielle Serial1 sur 19 (RX1) / 18 (TX1)
  #define BTSerie Serial1
#endif

bool connecte = false;
unsigned long dernierEnvoi = 0;
int compteur = 0;

String envoie(const String& cmd, unsigned long attente = 1500) {
  BTSerie.print(cmd);
  BTSerie.print("\r\n");
  String rep = "";
  unsigned long t = millis();
  while (millis() - t < attente) {
    while (BTSerie.available()) rep += (char)BTSerie.read();
  }
  rep.trim();
  Serial.print(cmd); Serial.print("  ->  ");
  Serial.println(rep.length() ? rep : "(rien)");
  return rep;
}

// Firmware HM-10 : connexion directe par adresse
bool firmwareHM10 = false;

bool connexionHM10() {
  String r = envoie(String("AT+CON") + RICARD_MAC, 12000);   // la connexion peut prendre ~10 s
  if (r.indexOf("OK+CONN") >= 0) firmwareHM10 = true;          // le module comprend AT+CON
  r.replace("OK+CONNA", "");
  if (r.indexOf("OK+CONNF") >= 0 || r.indexOf("OK+CONNE") >= 0) return false;
  return r.indexOf("OK+CONN") >= 0 || r.indexOf("CONNECTED") >= 0;
}

// Firmware BT05 / AT-09 : scan, puis connexion au numero qui correspond a l'adresse
bool connexionBT05() {
  String scan = envoie("AT+INQ", 6000);
  String mac = String(RICARD_MAC);
  mac.toUpperCase();

  int debut = 0;
  while (debut < (int)scan.length()) {
    int fin = scan.indexOf('\n', debut);
    if (fin < 0) fin = scan.length();
    String l = scan.substring(debut, fin);
    debut = fin + 1;

    String norm = l;
    norm.replace(":", "");
    norm.toUpperCase();
    int p = l.indexOf("+INQ:");
    if (p >= 0 && norm.indexOf(mac) >= 0) {
      int numero = l.substring(p + 5).toInt();
      String r = envoie(String("AT+CONN") + numero, 6000);
      return r.indexOf("CONN") >= 0 && r.indexOf("FAIL") < 0 && r.indexOf("ERR") < 0;
    }
  }
  Serial.println("RICARD introuvable dans le scan.");
  return false;
}

void setup() {
  Serial.begin(9600);
  BTSerie.begin(9600);
  delay(1000);

  Serial.println("=== Configuration de WILLIAM (maitre) ===");
  envoie("AT");
  envoie("AT+ROLE1");       // maitre
  envoie("AT+IMME1");       // HM-10 : attend nos commandes au lieu de se connecter seul
  envoie("AT+RESET");
  delay(1500);

  for (int essai = 1; essai <= 5 && !connecte; essai++) {
    Serial.print("--- Connexion a RICARD, essai "); Serial.println(essai);
    connecte = connexionHM10() || (!firmwareHM10 && connexionBT05());
  }

  if (connecte) {
    Serial.println("CONNECTE a RICARD : envoi des messages...");
  } else {
    Serial.println("ECHEC : verifier RICARD_MAC, que RICARD est allume et qu'aucun telephone n'est connecte.");
  }
}

void loop() {
  if (!connecte) return;   // pas connecte : on n'envoie rien

  // Message automatique toutes les 2 s
  if (millis() - dernierEnvoi >= 2000) {
    dernierEnvoi = millis();
    String msg = String("WESH RICARD ") + compteur++;
    BTSerie.println(msg);
    Serial.print("WILLIAM envoie : ");
    Serial.println(msg);
  }

  // Texte tape dans le Moniteur serie -> RICARD
  if (Serial.available()) BTSerie.write(Serial.read());

  // Reponses eventuelles de RICARD
  if (BTSerie.available()) Serial.write(BTSerie.read());
}
