// ArduinoMergan: Ampelsteuerung einer Kreuzung (LF7, ITS25-1)
// Hier geht alles los. loop() rennt immer wieder von oben nach unten durch.
// Die Nummern passen zum Diagramm in der README.

// Die Reihenfolge ist wichtig: Eine Datei kennt nur die Dateien über ihr.
#include "config.h"
#include "typen.h"
#include "zustand.h"
#include "ausgaben.h"
#include "eingaben.h"
#include "kfz.h"
#include "fahrplan.h"
#include "nacht_rtw.h"
#include "bahn.h"
#include "pfeile.h"
#include "supervisor.h"
#include "bus.h"
#include "sicherheit.h"
#include "anzeige.h"
#include "akustik.h"

// Läuft einmal beim Einschalten.
void setup() {
  pinsEinrichten();
  ausgabenSchreiben();  // erstmal alles Rot, das Display braucht kurz
  anzeigeStarten();

  // Wir tun so, als wäre die Bahn gerade durch. Dann ist West-Ost dran (E1).
  uhrzeit = millis();
  schrittStart = uhrzeit;
  minutenStart = uhrzeit - PLAN_ENDE[MODUS_BAHN];
}

// Läuft danach in Dauerschleife, richtig oft pro Sekunde. Pause gibt es nicht, lol.
void loop() {
  uhrzeit = millis();  // einmal auf die Uhr schauen

  eingabenLesen();    // 1 Welcher Taster wurde gedrückt?
  bahnAblauf();       // 2 Kommt die Bahn?
  modusBestimmen();   // 3 Was ist gerade am wichtigsten?
  modusAusfuehren();  // 4 Was sollen die Ampeln zeigen?
  pfeileBerechnen();  // 5 Welche Pfeile sollen leuchten?
  busAblauf();        // 5 Darf der Bus fahren?

  if (!sollbildIstSicher()) {  // 6 Baut gleich jemand einen Unfall?
    failsafe();                // Dann lieber alles Rot, sicher ist sicher.
  }

  ausgabenSchreiben();     // 7 Jetzt erst gehen die LEDs an
  anzeigeAktualisieren();  // 7 Display
  akustikAblauf();         // 7 Buzzer
}
