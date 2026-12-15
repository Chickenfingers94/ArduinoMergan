// =============================================================
// pfeile.h – Abbiegepfeile nach Konfliktmatrix
// Meilenstein: M5                        Erklärt von: TODO
//
// Was:   Entscheidet für jeden der 8 Pfeile, ob er leuchten darf.
// Warum: Ein Pfeil erlaubt Abbiegen bei Rot – er darf deshalb nur
//        leuchten, wenn kein Konfliktstrom Grün hat (A3.3) und keiner
//        in den nächsten 3 s Grün bekommt (A3.4).
// Grundlage: docs/konfliktmatrix.md (von uns ausgefüllt)
// Anforderungen: A3.1–A3.4, A4.4, A5.4, B2.5
// =============================================================
#pragma once
#include "config.h"
#include "zustand.h"
#include "bahn.h"

void pfeileBerechnen() {
  // Erst alle Pfeile aus – dann nur die erlaubten einschalten.
  for (byte r = 0; r < 4; r++) {
    pfeilLinks[r]  = false;
    pfeilRechts[r] = false;
  }
  // TODO M5: In Nacht und RTW bleiben alle aus (A4.4, A5.4).
  // TODO M5: Sonst: Ergebnis der Konfliktmatrix je Phase eintragen.
  // TODO M9: Pfeile in Richtung Süd aus, solange suedarmGesperrt() (B2.5).
}
