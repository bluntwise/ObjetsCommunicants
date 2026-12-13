// Scanner I2C : cherche les peripheriques I2C (ex : ecran LCD) et affiche leur adresse.
// Due : teste Wire (broches 20 SDA / 21 SCL) et Wire1 (broches SDA1 / SCL1, pres de AREF).
// Uno : teste Wire (A4 SDA / A5 SCL).
// Moniteur serie : 9600 baud (Due : port Programming ou Native).

#include <Wire.h>

#if defined(ARDUINO_ARCH_AVR)
  #define Console Serial
#else
  class DoubleSortie : public Print {
  public:
    size_t write(uint8_t c) { Serial.write(c); SerialUSB.write(c); return 1; }
  };
  DoubleSortie Console;
#endif

void scanner(TwoWire& bus, const char* nom) {
  bus.begin();
  int trouves = 0;
  Console.print("Scan de "); Console.println(nom);
  for (uint8_t adr = 1; adr < 127; adr++) {
    bus.beginTransmission(adr);
    if (bus.endTransmission() == 0) {
      Console.print("  Peripherique trouve a l'adresse 0x");
      if (adr < 16) Console.print("0");
      Console.println(adr, HEX);
      trouves++;
    }
  }
  if (trouves == 0) Console.println("  Rien trouve");
}

void setup() {
  Serial.begin(9600);
#if !defined(ARDUINO_ARCH_AVR)
  SerialUSB.begin(9600);
#endif
  delay(3000);
}

void loop() {
  scanner(Wire, "Wire (Due : 20/21, Uno : A4/A5)");
#if !defined(ARDUINO_ARCH_AVR)
  scanner(Wire1, "Wire1 (Due : SDA1/SCL1 pres de AREF)");
#endif
  Console.println("---");
  delay(5000);
}
