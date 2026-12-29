// =============================================================
// kfz.h – Verkehrsampeln und Grundzustand
// Meilenstein: M2                        Erklärt von: TODO
//
// Was:   Hilfsfunktionen, um Kfz-Ampeln im Sollbild zu setzen, und
//        der Grundzustand der Kreuzung.
// Warum: Grundzustand wird von mehreren Modi gebraucht (Start, nach
//        Fußgängerzyklus, nach Nacht, nach RTW, nach Bahnübergang).
// Anforderungen: A2.1, A2.4
// Entscheidung: E1 – West-Ost Grün, Nord-Süd Rot, Überwege N/S Grün
// =============================================================
#pragma once
#include "zustand.h"

// Setzt die Ampeln West und Ost auf dasselbe Signalbild.
void westOstSetzen(KfzSignal signal) {
  kfz[WEST] = signal;
  kfz[OST]  = signal;
}

// Setzt die Ampeln Nord und Süd auf dasselbe Signalbild.
void nordSuedSetzen(KfzSignal signal) {
  kfz[NORD] = signal;
  kfz[SUED] = signal;
}

// Schreibt den Grundzustand (E1) ins Sollbild.
void grundzustandSetzen() {
  westOstSetzen(KFZ_GRUEN);
  nordSuedSetzen(KFZ_ROT);
  fussNS = FUSS_GRUEN;
  fussWO = FUSS_ROT;
  countdownNS = -1;   // keine Zeit auf dem LCD
  countdownWO = -1;
}
