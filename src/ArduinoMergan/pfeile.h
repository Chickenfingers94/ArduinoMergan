// Block 5: Abbiegepfeile
// Pfeil an heißt: Bieg ab, es kommt dir keiner in die Quere.
// Welcher Pfeil wann darf, zeigt docs/konfliktmatrix.md.
// Anforderungen: A3.1 bis A3.4, A4.4, A5.4, B2.5
#pragma once
#include "zustand.h"

void pfeileBerechnen() {
  // Erst mal alle Pfeile aus.
  for (byte r = 0; r < 4; r++) {
    pfeilLinks[r]  = false;
    pfeilRechts[r] = false;
  }

  // Kommt die Bahn, steht alles außer Süd. Dann darf Süd abbiegen.
  // Nachts und beim Rettungswagen sind Pfeile verboten, und sonst läuft oder
  // fährt da immer irgendwer rum (E21).
  if (modus == MODUS_BAHN && !nachtAktiv && kfz[SUED] == KFZ_GRUEN) {
    pfeilLinks[SUED]  = true;
    pfeilRechts[SUED] = true;
  }
}
