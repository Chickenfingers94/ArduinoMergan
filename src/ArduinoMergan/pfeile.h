// Block 5: Abbiegepfeile
// Ein Pfeil heißt: Du darfst abbiegen, keiner kommt dir in die Quere.
// Welcher Pfeil wann darf, zeigt docs/konfliktmatrix.md.
// Anforderungen: A3.1 bis A3.4, A4.4, A5.4, B2.5
// Erklärt von: TODO
#pragma once
#include "config.h"
#include "zustand.h"
#include "bahn.h"

void pfeileBerechnen() {
  // Erst mal alle Pfeile aus.
  for (byte r = 0; r < 4; r++) {
    pfeilLinks[r]  = false;
    pfeilRechts[r] = false;
  }

  // Nur wenn die Bahn kommt, steht alles außer Süd. Dann darf Süd abbiegen.
  // Sonst gehen immer irgendwo Fußgänger oder fahren Autos (E21).
  if (modus == MODUS_BAHN && kfz[SUED] == KFZ_GRUEN) {
    pfeilLinks[SUED]  = true;
    pfeilRechts[SUED] = true;
  }
}
