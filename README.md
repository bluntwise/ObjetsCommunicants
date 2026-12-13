# ObjetsCommunicants

Codes Arduino du projet (Arduino Uno). Un dossier par sketch : ouvrir le `.ino` dans l'IDE Arduino.
Le câblage de chaque montage est décrit en commentaire en haut du `.ino`.

| Dossier | Contenu |
|---|---|
| [`01_blink`](01_blink/01_blink.ino) | LED qui clignote (broche 13) |
| [`02_bouton_led`](02_bouton_led/02_bouton_led.ino) | Bouton poussoir (broche 2) qui allume la LED |
| [`03_potentiometre_led`](03_potentiometre_led/03_potentiometre_led.ino) | Potentiomètre (A0) qui règle la luminosité d'une LED en PWM (broche 9) |
| [`04_temperature_lm35`](04_temperature_lm35/04_temperature_lm35.ino) | Capteur de température LM35 (A0) |
| [`05_bluetooth_communication`](05_bluetooth_communication/05_bluetooth_communication.ino) | Code du TP : échange Bluetooth ↔ Moniteur série (HC-05 ou BLE) |
| [`06_hc05_lire_infos`](06_hc05_lire_infos/06_hc05_lire_infos.ino) | HC-05 : lire nom, PIN, adresse (mini mode AT, EN sur D9) |
| [`07_hc05_configuration`](07_hc05_configuration/07_hc05_configuration.ino) | HC-05 : remise à zéro, esclave, PIN 1234, 9600 baud, nouveau nom |
| [`08_ble_renommer`](08_ble_renommer/08_ble_renommer.ino) | Module BLE HM-10 / AT-09 / BT05 : changer le nom |
| [`09_bluetooth_detecter_vitesse`](09_bluetooth_detecter_vitesse/09_bluetooth_detecter_vitesse.ino) | Diagnostic : trouve la vitesse à laquelle le module répond |
| [`10_ble_esclave_ricard`](10_ble_esclave_ricard/10_ble_esclave_ricard.ino) | 2 cartes : RICARD (esclave BLE) reçoit et affiche les messages |
| [`11_ble_maitre_william`](11_ble_maitre_william/11_ble_maitre_william.ino) | 2 cartes : WILLIAM (maître BLE) se connecte à RICARD et envoie |
| [`12_ble_ricard_ecran_lcd`](12_ble_ricard_ecran_lcd/12_ble_ricard_ecran_lcd.ino) | RICARD affiche le message reçu sur un LCD 16x2 I2C à l'adresse 0x3E (bibliothèque « Grove - LCD RGB Backlight ») |
| [`13_i2c_scanner`](13_i2c_scanner/13_i2c_scanner.ino) | Diagnostic : trouve l'adresse d'un écran ou capteur I2C |
| [`schemas/`](schemas/) | Schémas de câblage |

Un seul `.ino` par dossier, sinon erreur `redefinition of 'void setup()'`.

## Câblage Bluetooth

![Câblage HC-05](schemas/cablage_hc05.svg)

| Module | Arduino |
|---|---|
| VCC | 5V |
| GND | GND |
| TXD | D10 (fil direct) |
| RXD | D11 via pont diviseur : D11 → 1 kΩ → RXD, RXD → 2 kΩ → GND (RXD accepte 3,3 V max) |
| EN (HC-05) | rien, ou D9 via pont diviseur pour `06` et `07` |
| STATE, BRK | rien |

Ne pas utiliser D0/D1 : liaison USB, bloque le téléversement.

**Arduino Due** (mallette transparente) : pas de `SoftwareSerial`, on utilise `Serial1`.
TXD du module → 19 (RX1), RXD du module ← 18 (TX1) en direct, sans pont diviseur (la Due est en 3,3 V).
VCC → 5V, GND → GND. Dans l'IDE : carte « Arduino Due (Programming Port) », câble USB sur le port Programming.
`10_ble_esclave_ricard` et `11_ble_maitre_william` marchent sur Uno et Due sans modification.

## HC-05 ou BLE ?

| | HC-05 (Bluetooth classique) | HM-10 / AT-09 / BT05 (BLE) |
|---|---|---|
| Broches | STATE, RXD, TXD, GND, VCC, EN | STATE, VCC, GND, TXD, RXD, BRK |
| Android | Paramètres > Bluetooth, PIN `1234`, puis app onglet **Bluetooth Classic** | App onglet **Bluetooth LE**, pas de PIN |
| iPhone | Non compatible | LightBlue > service `FFE0` > caractéristique `FFE1` (UTF-8 String) |
| Commandes AT | Mode AT : EN à 5V au démarrage, 38400 baud, `AT+NAME=XXX` | Téléphone déconnecté, 9600 baud, `AT+NAMEXXX` |

App Android : « Serial Bluetooth Terminal » > ☰ > Devices > onglet > SCAN > choisir le module.

**LED du HC-05** :
- clignotement rapide : allumé, non connecté (visible)
- double flash toutes les ~2 s : connecté
- clignotement lent (~1 fois / 2 s) : mode AT (invisible)

**LED du module BLE** : clignote = non connecté, fixe = connecté.

## Deux cartes : WILLIAM envoie, RICARD reçoit (BLE)

1. Carte RICARD : téléverser `10_ble_esclave_ricard`, noter l'adresse affichée (`OK+ADDR:...` ou `+LADDR=...`).
2. Copier cette adresse dans `RICARD_MAC` de `11_ble_maitre_william` (12 caractères, sans `:`).
3. Carte WILLIAM : téléverser `11_ble_maitre_william`. Attendre `CONNECTE a RICARD`.
4. Moniteur série de RICARD : `RICARD a recu : Bonjour RICARD 0`, `1`, `2`…

Deux cartes sur le même PC : une fenêtre d'IDE par carte, chacune avec son port (Outils > Port).
Aucun téléphone connecté aux modules pendant ce test. LED des deux modules fixe = connectés.

## Dépannage

| Symptôme | Cause probable |
|---|---|
| `not in sync: resp=0x00` au téléversement | Fils sur D0/D1, mauvaise carte ou mauvais port |
| `unable to open port /dev/cu.usbmodemXXXX` | Port renommé : choisir le nouveau dans Outils > Port |
| Rien dans « Output » | Les `Serial.print` sont dans Outils > Moniteur série (9600 baud) |
| `□□□` en continu | D10 ne reçoit pas le TXD du module (fil, rangée de breadboard) |
| Messages coupés, l'Arduino redémarre | Chute du 5V : court-circuit ou VCC/GND inversés |
| HC-05 invisible, réponses `+INQ:...` | Module en maître : lancer `07_hc05_configuration` |
| Valeurs de température folles (200-340 °C) | LM35 non alimenté ou mal câblé |
