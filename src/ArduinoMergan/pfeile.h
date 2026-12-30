// =============================================================
// pfeile.h – Abbiegepfeile nach Konfliktmatrix
// Block 5 im Diagramm (README.md)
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
  // Erst alle Pfeile aus. So sind sie auch bei Nacht und RTW aus (A4.4, A5.4).
  for (byte r = 0; r < 4; r++) {
    pfeilLinks[r]  = false;
    pfeilRechts[r] = false;
  }

  // Im Grundzustand und im Fußgängerzyklus zeigen die Überwege N/S Grün
  // (oder werden gleich Grün). Damit hat jeder Pfeil einen Konflikt (E21).
  // Konfliktfrei ist nur die Bahn-Räumung: Dort zeigt allein Süd Grün.
  // A3.4: Danach dauert es 4 s bis West-Ost Grün und 3 s bis zu einem Bus.
  if (modus == MODUS_BAHN && kfz[SUED] == KFZ_GRUEN) {
    pfeilLinks[SUED]  = true;
    pfeilRechts[SUED] = true;
  }
}
