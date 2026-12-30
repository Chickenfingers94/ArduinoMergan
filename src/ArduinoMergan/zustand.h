// =============================================================
// zustand.h – gemeinsame Variablen aller Module
//
// Was:   Alles, was sich das Programm merken muss.
// Warum: Die Module teilen ihre Daten über diese Variablen. Funktionen
//        ruft ein Modul nur aus Dateien auf, die in ArduinoMergan.ino
//        vorher eingebunden sind.
//
// Wichtigste Idee: das SOLLBILD.
//   Die Module schreiben nur hinein, WAS die Ampeln zeigen sollen.
//   Erst ausgaben.h schaltet die LEDs – nachdem sicherheit.h das
//   Sollbild geprüft hat.
// =============================================================
#pragma once
#include <Arduino.h>
#include "typen.h"

// ---------------- Gemerkte Tastendrücke (eingaben.h) ----------------
bool anforderungGemerkt   = false;   // A2.3, A6.1: bleibt gesetzt, bis der Zyklus startet
bool rtwGemerkt[4] = {false, false, false, false};   // je Richtung ein Taster (A5.1)
bool busAngemeldet        = false;   // B1.2

// ---------------- Betriebsmodus (supervisor.h) ----------------
Modus modus = MODUS_GRUND;
bool nachtAktiv = false;             // A4.1, A4.3: ein und aus über die Taster
Richtung rtwRichtung = KEINE_RICHTUNG;   // dieser RTW ist gerade dran
byte schritt = 0;                    // aktueller Schritt im laufenden Ablauf
unsigned long schrittStart = 0;      // millis() beim Beginn des Schritts
unsigned long westOstGruenSeit = 0;  // für die Mindestzeit Grün (Tabelle 1)

// ---------------- Bahnübergang (bahn.h) ----------------
byte bahnSchritt = 0;                // 0 = frei, 1 bis 7 = Schritte aus Tabelle 3
unsigned long bahnSchrittStart = 0;
unsigned long bahnZyklusStart  = 0;
byte bahnGleis = 0;                  // 0 = Bahn aus West, 1 = aus Ost

// ---------------- Busampel (bus.h) ----------------
unsigned long busStart = 0;          // millis() beim letzten Wechsel der Busampel
bool busVorlauf = false;             // true: West wartet, damit der Bus zuerst fährt (B1.4)

// ---------------- SOLLBILD: was angezeigt werden soll ----------------
// Index = Richtung (N, O, S, W). Startwert ist der Grundzustand (E1).
KfzSignal kfz[4] = {KFZ_ROT, KFZ_GRUEN, KFZ_ROT, KFZ_GRUEN};
bool pfeilLinks[4];
bool pfeilRechts[4];
FussSignal fussNS = FUSS_GRUEN;
FussSignal fussWO = FUSS_ROT;
WeissSignal busSignal = WEISS_HALT;
Lichtzeichen bahnLicht = LZ_AUS;
WeissSignal tramSignal[2] = {WEISS_HALT, WEISS_HALT};   // [0] West, [1] Ost

// LCD-Countdown in Sekunden, -1 = keine Zeit anzeigen (A2.11)
int countdownNS = -1;
int countdownWO = -1;

// =============================================================
// Hilfsfunktion: Ist seit "start" mindestens "dauer" ms vergangen?
// Das Grundprinzip des ganzen Programms (statt delay()).
// =============================================================
bool zeitUm(unsigned long start, unsigned long dauer) {
  return millis() - start >= dauer;
}

// Wie viele ms fehlen noch, bis seit "start" die "dauer" um ist?
unsigned long restZeit(unsigned long start, unsigned long dauer) {
  unsigned long vergangen = millis() - start;
  if (vergangen >= dauer) return 0;
  return dauer - vergangen;
}

// Millisekunden in Sekunden für das LCD, aufgerundet: 5200 ms zeigt 6.
int aufSekunden(unsigned long rest) {
  if (rest == 0) return 1;   // "in 0s" soll nie auf dem LCD stehen
  return (rest + 999) / 1000;
}
