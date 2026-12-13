#include <SoftwareSerial.h>

#define RxD 10    //Pin 10 pour arduino RX --> vers TxD de la carte Bluetooth
#define TxD 11    //Pin 11 pour arduino TX --> vers RxD de la carte Bluetooth

SoftwareSerial BTSerie(RxD,TxD);

void setup() {
  // put your setup code here, to run once:
    InitCommunicationSerie() ;
  Serial.println("Initialisation carte : Ok");


  // Configuration du bluetooth
  pinMode(RxD, INPUT);
  pinMode(TxD, OUTPUT);

  InitCommunicationBluetoothSerie();

}

void loop() {
  char c;

  if (BTSerie.available()) {
    Serial.print("Reception de : ");
    while (BTSerie.available()) {
      c = BTSerie.read();
      Serial.print(c);
    }
  }

  if (Serial.available()) {
    Serial.print("Envoie vers Bluetooth : ");
    while (Serial.available()) {
      c = Serial.read();
      Serial.print(c);
      BTSerie.print(c);
    }

  }

  delay(1000);

}

//--------------------------------
// Initialisation de la communication serie avec l'ordinateur

void InitCommunicationSerie() {
  Serial.begin(9600);
  while (!Serial) {
  }
  Serial.println("Demarrage connexion serie : Ok");
}


void InitCommunicationBluetoothSerie() {
  BTSerie.begin(9600);  //38400 / 57600 / 38400
  while (!BTSerie) {
      Serial.println("Attente reponse bluetooth");
  }
  Serial.println("Demarrage connexion bluetooth serie : Ok");
}