// Block 2: Bahnübergang (und 4a: Kreuzung räumen)
// Jede Minute kommt eine Bahn, auch bei Nacht. Der ist alles andere egal.
// Der Ablauf hat 7 Schritte und steht in Tabelle 3.
// Anforderungen: B2.1 bis B2.7
#pragma once
#include "config.h"
#include "zustand.h"
#include "kfz.h"

// Welche Lichter gehören zu welchem Schritt?
void bahnSignaleSetzen() {
  bahnLicht = LZ_AUS;
  if (bahnSchritt == 3) bahnLicht = LZ_GELB;
  if (bahnSchritt >= 4) bahnLicht = LZ_ROT;

  // Erst zeigen beide Gleise Halt. Dann darf nur das richtige fahren.
  tramSignal[0] = WEISS_HALT;
  tramSignal[1] = WEISS_HALT;
  if (bahnSchritt == 5) tramSignal[bahnGleis] = WEISS_FREI;
  if (bahnSchritt == 6) tramSignal[bahnGleis] = WEISS_ERWARTEN;
}

// Zählt die Schritte weiter.
void bahnAblauf() {
  if (bahnSchritt == 0) {
    // Eine Minute um? Dann kommt die nächste Bahn.
    if (zeitUm(minutenStart, ZEIT_BAHN_TAKT)) {
      minutenStart += ZEIT_BAHN_TAKT;  // hier fängt auch der Fahrplan von vorne an
      bahnSchritt = 1;
      bahnSchrittStart = uhrzeit;
    }
  } else if (zeitUm(bahnSchrittStart, ZEIT_BAHN_SCHRITT[bahnSchritt - 1])) {
    // Schritt fertig, der nächste kommt. (Das -1 oben: Listen zählen ab 0.)
    bahnSchritt++;
    bahnSchrittStart = uhrzeit;
    if (bahnSchritt > 7) {
      bahnSchritt = 0;            // Bahn ist durch
      bahnGleis = 1 - bahnGleis;  // die nächste kommt von der anderen Seite
    }
  }
  bahnSignaleSetzen();
}

// Räumt Süd noch? Danach darf auch ein Rettungswagen los (E13).
bool suedMussRaeumen() {
  return bahnSchritt >= 1 && bahnSchritt <= BAHN_PFLICHTSCHRITTE;
}

// Darf gerade niemand nach Süden fahren? Das prüft Block 6.
bool suedarmGesperrt() {
  return bahnSchritt >= 2;
}

// 4a: Nur Süd bekommt Grün und haut ab. Auf den Gleisen parken wäre eher ungünstig.
void bahnRaeumungAblauf() {
  fussgaengerRotSetzen();
  umschaltenAuf(false, false, phaseLohntSich, false);
}
