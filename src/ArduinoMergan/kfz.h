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
  // TODO M2
}

// Setzt die Ampeln Nord und Süd auf dasselbe Signalbild.
void nordSuedSetzen(KfzSignal signal) {
  // TODO M2
}

// Schreibt den Grundzustand (E1) ins Sollbild.
void grundzustandSetzen() {
  // TODO M2: West-Ost Grün, Nord-Süd Rot, fussNS Grün, fussWO Rot,
  //          keine Countdowns auf dem LCD
}
