// Block 4e: Abbiegephasen, und Block 5: Abbiegepfeile
// Pfeil an heißt: Bieg ab, es kommt dir keiner in die Quere.
// Ist das Grün einer Straße vorbei, dürfen ihre Linksabbieger los (E21).
// Dabei biegt die andere Straße rechts ab, das stört niemanden (docs/konfliktmatrix.md).
// Anforderungen: A3.1 bis A3.4, A4.4, A5.4, B2.5
#pragma once
#include "config.h"
#include "zustand.h"
#include "kfz.h"

// 4e: Alle Autos und Fußgänger stehen, nur die Pfeile leuchten.
void pfeilPhaseAblauf() {
  fussgaengerRotSetzen();
  umschaltenAuf(false, false, false, false);
}

void pfeileBerechnen() {
  bool alleStehen = zeitUm(schrittStart, ZEIT_GELB + ZEIT_SICHERHEITSZONE);
  bool nachWestOst  = (modus == MODUS_PFEILE_WO && alleStehen && phaseLohntSich);
  bool nachNordSued = (modus == MODUS_PFEILE_NS && alleStehen && phaseLohntSich);
  // Räumt Süd für die Bahn, fährt sonst keiner. Dann darf Süd auch abbiegen.
  bool suedRaeumt = (modus == MODUS_BAHN && kfz[SUED] == KFZ_GRUEN
                     && zeitUm(schrittStart, ZEIT_UMSCHALTEN));

  pfeilLinks[WEST]  = nachWestOst;
  pfeilLinks[OST]   = nachWestOst;
  pfeilRechts[NORD] = nachWestOst;
  pfeilRechts[SUED] = nachWestOst || suedRaeumt;

  pfeilLinks[NORD]  = nachNordSued;
  pfeilLinks[SUED]  = nachNordSued || suedRaeumt;
  pfeilRechts[WEST] = nachNordSued;
  pfeilRechts[OST]  = nachNordSued;
}
