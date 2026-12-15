// =============================================================
// zustand.h – gemeinsame Variablen aller Module
//
// Was:   Alles, was sich das Programm merken muss.
// Warum: Die Module tauschen Informationen nur über diese Variablen
//        aus, nicht über gegenseitige Funktionsaufrufe. So bleibt
//        jedes Modul für sich verständlich.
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
bool nachtTasterGedrueckt = false;   // Ereignis, wird im Supervisor verarbeitet
Richtung rtwRichtung      = KEINE_RICHTUNG;   // aus welcher Richtung kommt der RTW?
bool busAngemeldet        = false;   // B1

// ---------------- Betriebsmodus (supervisor.h) ----------------
Modus modus = MODUS_GRUND;
bool nachtAktiv = false;
byte schritt = 0;                    // aktueller Schritt im laufenden Ablauf
unsigned long schrittStart = 0;      // millis() beim Beginn des Schritts

// ---------------- Bahnübergang (bahn.h) ----------------
byte bahnSchritt = 0;                // 0 = frei, 1 bis 7 = Schritte aus Tabelle 3
unsigned long bahnSchrittStart = 0;
unsigned long bahnZyklusStart  = 0;
byte bahnGleis = 0;                  // 0 = Bahn aus West, 1 = aus Ost

// ---------------- SOLLBILD: was angezeigt werden soll ----------------
KfzSignal kfz[4];                    // Index = Richtung
bool pfeilLinks[4];
bool pfeilRechts[4];
FussSignal fussNS = FUSS_AUS;
FussSignal fussWO = FUSS_AUS;
WeissSignal busSignal = WEISS_AUS;
Lichtzeichen bahnLicht = LZ_AUS;
WeissSignal tramSignal[2];           // [0] West, [1] Ost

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
