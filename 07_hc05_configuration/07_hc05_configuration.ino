// HC-05 : remise a zero + esclave + PIN 1234 + 9600 baud + nouveau nom (mode AT complet)
// Utile si le module a ete reconfigure (ex : MASTER_1, PIN inconnu, invisible sur Android).
// Cablage : comme 05_bluetooth_communication + EN <- D9 via pont diviseur 1k/2k.
//
// Etapes :
//   1. Televerser, ouvrir le Moniteur serie (9600 baud).
//   2. Au message "MAINTENANT", debrancher puis rebrancher le VCC du HC-05
//      (EN a 5V au demarrage = mode AT, LED qui clignote lentement).
//      Module avec bouton : on peut aussi maintenir le bouton pendant le rebranchement.
//   3. Attendre "OK" apres chaque commande.
//   4. Retirer le fil EN, debrancher/rebrancher le VCC (LED clignote vite),
//      puis televerser 05_bluetooth_communication.
// Pour seulement renommer : garder uniquement "AT" et "AT+NAME=...".

#include <SoftwareSerial.h>

#define EN_PIN 9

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
  pinMode(EN_PIN, OUTPUT);
  digitalWrite(EN_PIN, HIGH);   // EN a 5V = remplace le bouton

  Serial.println("Debranche puis rebranche le VCC du HC-05 MAINTENANT (10 s)...");
  delay(10000);

  BTSerie.begin(38400);   // vitesse du mode AT
  delay(1000);

  envoie("AT");
  envoie("AT+ORGL");             // config usine
  envoie("AT+RMAAD");            // oublie les appareils memorises
  envoie("AT+ROLE=0");           // esclave
  envoie("AT+PSWD=1234");
  envoie("AT+UART=9600,0,0");    // vitesse pour le code du TP
  envoie("AT+NAME=HC05-GRP1");
  envoie("AT+ROLE?");
  envoie("AT+NAME?");

  digitalWrite(EN_PIN, LOW);
  Serial.println("FINI : retire le fil EN, puis debranche/rebranche le VCC du HC-05");
}

void loop() {}
