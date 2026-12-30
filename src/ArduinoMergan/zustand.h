// Das Gedächtnis vom Programm. Alle Dateien schauen hier rein.
// Das Sollbild ist unser Wunschzettel: Es sagt, was die Ampeln zeigen sollen.
// Erst Block 7 macht daraus echtes Licht.
#pragma once
#include <Arduino.h>
#include "typen.h"

// Welche Taster wurden gedrückt?
bool anforderungGemerkt   = false;                  // Fußgänger wollen rüber
bool rtwGemerkt[4] = {false, false, false, false};  // Rettungswagen, je Richtung
bool busAngemeldet        = false;                  // ein Bus wartet

// Was macht die Kreuzung gerade?
Modus modus = MODUS_GRUND;
bool nachtAktiv = false;
Richtung rtwRichtung = KEINE_RICHTUNG;  // dieser Rettungswagen ist dran
byte schritt = 0;                       // bei welchem Schritt sind wir?
unsigned long schrittStart = 0;         // wann hat er angefangen?
unsigned long westOstGruenSeit = 0;     // seit wann haben West und Ost Grün?

// Bahn
byte bahnSchritt = 0;  // 0: keine Bahn, 1 bis 7: Schritte aus Tabelle 3
unsigned long bahnSchrittStart = 0;
unsigned long bahnZyklusStart  = 0;
byte bahnGleis = 0;  // 0: aus Westen, 1: aus Osten

// Bus
unsigned long busStart = 0;
bool busVorlauf = false;  // der Bus darf vor den Autos los

// Das Sollbild. Am Anfang haben West und Ost Grün (E1).
KfzSignal kfz[4] = {KFZ_ROT, KFZ_GRUEN, KFZ_ROT, KFZ_GRUEN};
bool pfeilLinks[4];
bool pfeilRechts[4];
FussSignal fussNS = FUSS_GRUEN;
FussSignal fussWO = FUSS_ROT;
WeissSignal busSignal = WEISS_HALT;
Lichtzeichen bahnLicht = LZ_AUS;
WeissSignal tramSignal[2] = {WEISS_HALT, WEISS_HALT};

// Sekunden auf dem Display. Bei -1 steht dort keine Zeit.
int countdownNS = -1;
int countdownWO = -1;

// Unsere Stoppuhr: Ist die Zeit schon um?
// Mit delay() würde alles einfrieren und keiner merkt den Taster. Also so.
bool zeitUm(unsigned long start, unsigned long dauer) {
  return millis() - start >= dauer;
}

// Wie viel Zeit ist noch übrig?
unsigned long restZeit(unsigned long start, unsigned long dauer) {
  unsigned long vergangen = millis() - start;
  if (vergangen >= dauer) return 0;
  return dauer - vergangen;
}

// Macht aus Millisekunden ganze Sekunden, immer aufgerundet.
int aufSekunden(unsigned long rest) {
  if (rest == 0) return 1;  // "in 0s" sieht doof aus
  return (rest + 999) / 1000;
}
