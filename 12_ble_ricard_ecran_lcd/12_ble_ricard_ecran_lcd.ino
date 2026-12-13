// Carte RICARD (Due) : recoit les messages de WILLIAM par BLE et les affiche sur un ecran LCD 16x2 I2C.
// Ecran a l'adresse I2C 0x3E (type Grove LCD RGB Backlight, trouve avec 13_i2c_scanner).
// Bibliotheque : "Grove - LCD RGB Backlight" (Seeed) : Outils > Gerer les bibliotheques.
// (Un LCD avec module PCF8574 a l'adresse 0x27 / 0x3F demanderait "LiquidCrystal I2C" a la place.)
//
// Cablage module BLE (Due) : STATE -> rien, VCC -> 5V, GND -> GND, TXD -> 19 (RX1),
//                            RXD <- 18 (TX1) en direct, BRK -> rien.
// Cablage LCD I2C (Due)    : GND -> GND, VCC -> 5V, SDA -> 20 (SDA), SCL -> 21 (SCL).
// Cablage LCD I2C (Uno)    : GND -> GND, VCC -> 5V, SDA -> A4, SCL -> A5.
// Cablage Grove Speaker   : GND -> GND, VCC -> 5V, SIG -> D8 (volume : potentiometre du module).
// Rien ne s'affiche : verifier l'adresse avec 13_i2c_scanner (doit trouver 0x3E sur Wire).
// Moniteur serie : 9600 baud (port Programming ou Native).

#include <Wire.h>
#include "rgb_lcd.h"

rgb_lcd lcd;

#define SPEAKER_PIN 8

#if defined(ARDUINO_ARCH_AVR)
  #include <SoftwareSerial.h>
  SoftwareSerial BTSerie(10, 11);  // RX, TX
  #define Console Serial
#else
  #define BTSerie Serial1          // Due : 19 (RX1) / 18 (TX1)
  class DoubleSortie : public Print {
  public:
    size_t write(uint8_t c) { Serial.write(c); SerialUSB.write(c); return 1; }
  };
  DoubleSortie Console;
#endif

String ligne = "";

// Joue une note : frequence en Hz, duree en ms.
// Onde carree "a la main" car tone() n'existe pas sur la Due.
void note(unsigned int frequence, unsigned int duree) {
  unsigned long demiPeriode = 500000UL / frequence;   // en microsecondes
  unsigned long fin = millis() + duree;
  while (millis() < fin) {
    digitalWrite(SPEAKER_PIN, HIGH);
    delayMicroseconds(demiPeriode);
    digitalWrite(SPEAKER_PIN, LOW);
    delayMicroseconds(demiPeriode);
  }
}

// Petit bip a deux tons a chaque message recu
void bip() {
  note(1500, 80);
  delay(40);
  note(2000, 80);
}

void afficher(const String& texte) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Message recu :");
  lcd.setCursor(0, 1);
  lcd.print(texte.substring(0, 16));   // 16 caracteres max par ligne
}

void setup() {
  Serial.begin(9600);
#if !defined(ARDUINO_ARCH_AVR)
  SerialUSB.begin(9600);
#endif
  BTSerie.begin(9600);
  pinMode(SPEAKER_PIN, OUTPUT);

  lcd.begin(16, 2);
  lcd.setRGB(0, 120, 255);   // couleur du retroeclairage (si l'ecran est RGB)
  lcd.setCursor(0, 0);
  lcd.print("RICARD pret");
  lcd.setCursor(0, 1);
  lcd.print("En attente...");

  Console.println("RICARD pret, en attente des messages de WILLIAM...");
}

void loop() {
  while (BTSerie.available()) {
    char c = BTSerie.read();
    if (c == '\n') {
      ligne.trim();
      if (ligne.length()) {
        Console.print("RICARD a recu : ");
        Console.println(ligne);
        afficher(ligne);
        bip();
      }
      ligne = "";
    } else {
      ligne += c;
    }
  }
}
