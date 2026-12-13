// Diagnostic : trouve la vitesse et la fin de ligne auxquelles le module repond a "AT"
// Marche pour HC-05 (en mode AT) et HM-10 / AT-09 / BT05 (telephone deconnecte).
// Cablage Uno : TXD -> D10, RXD <- D11 via pont diviseur 1k/2k.
// Cablage Due : TXD -> 19 (RX1), RXD <- 18 (TX1) en direct. Port USB Programming ou Native.
// Tout "(rien)" : probleme de cablage (essayer d'inverser D10 et D11).
// Moniteur serie : 9600 baud.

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

long vitesses[] = {9600, 38400, 115200, 57600, 19200, 4800};
const char* fins[] = {"", "\r\n"};

void setup() {
  Serial.begin(9600);
#if !defined(ARDUINO_ARCH_AVR)
  SerialUSB.begin(9600);
  delay(4000);   // temps d'ouvrir le Moniteur serie (port Native)
#endif
  delay(1000);
  Console.println("Recherche de la vitesse du module...");

  for (int v = 0; v < 6; v++) {
    for (int f = 0; f < 2; f++) {
      BTSerie.begin(vitesses[v]);
      delay(200);
      while (BTSerie.available()) BTSerie.read();  // vide le tampon

      BTSerie.print("AT");
      BTSerie.print(fins[f]);

      String rep = "";
      unsigned long t = millis();
      while (millis() - t < 1000) {
        while (BTSerie.available()) rep += (char)BTSerie.read();
      }

      Console.print(vitesses[v]);
      Console.print(f == 0 ? " sans fin de ligne : " : " avec CR+LF       : ");
      Console.println(rep.length() ? rep : "(rien)");
      BTSerie.end();
    }
  }
  Console.println("Termine.");
}

void loop() {}
