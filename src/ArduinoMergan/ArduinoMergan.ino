// =============================================================
// ArduinoMergan – Ampelsteuerung einer Straßenkreuzung
// LF7, ITS25-1 · Arduino Mega 2560 · Simulator Velxio
//
// Aufbau: Jedes Modul steht in einer eigenen .h-Datei und wird hier
// eingebunden. Die Module tauschen Daten nur über zustand.h aus.
// Diagramm und Blocknummern: README.md
// =============================================================

#include "config.h"       // Pins und Zeiten
#include "typen.h"        // eigene Datentypen
#include "zustand.h"      // gemeinsame Variablen + Sollbild
#include "ausgaben.h"     // Sollbild -> LEDs
#include "eingaben.h"     // Taster -> Merk-Variablen
#include "kfz.h"          // Kfz-Ampeln, Grundzustand
#include "fussgaenger.h"  // Fußgängerzyklus
#include "nacht_rtw.h"    // Nacht und RTW
#include "bahn.h"         // Bahnübergang (B2)
#include "supervisor.h"   // Modus nach Priorität
#include "pfeile.h"       // Abbiegepfeile
#include "bus.h"          // Busampel (B1)
#include "sicherheit.h"   // Prüfung + Failsafe
#include "anzeige.h"      // LCD
#include "akustik.h"      // Buzzer

void setup() {
  Serial.begin(9600);
  pinsEinrichten();
  anzeigeStarten();
  // Der Grundzustand ist schon in zustand.h eingestellt.
}

void loop() {
  // Die Nummern sind die Blöcke im Diagramm (README.md).
  eingabenLesen();              // 1 Taster merken
  bahnAblauf();                 // 2 Bahnübergang läuft immer
  modusBestimmen();             // 3 Supervisor: Was ist am wichtigsten?
  modusAusfuehren();            // 4 Ablauf des Modus -> Sollbild
  pfeileBerechnen();            // 5 Abbiegepfeile
  busAblauf();                  // 5 Busampel

  if (!sollbildIstSicher()) {   // 6 Sicher?
    failsafe();
  }

  ausgabenSchreiben();          // 7 Sollbild -> LEDs
  anzeigeAktualisieren();       // 7 LCD
  akustikAblauf();              // 7 Buzzer
}
