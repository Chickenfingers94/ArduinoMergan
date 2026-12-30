// Block 6: Sicher?
// Der Aufpasser. Er schaut auf den Wunschzettel, bevor eine Lampe angeht.
// Ist etwas gefährlich, wird alles Rot.
// Anforderungen: A3.3, B2.3, B2.5
// Erklärt von: TODO
#pragma once
#include "zustand.h"
#include "bahn.h"

// Fahren Autos, Fußgänger und Bus sich nicht in die Quere?
bool kfzSicher() {
  bool westOstRot  = (kfz[WEST] == KFZ_ROT && kfz[OST] == KFZ_ROT);
  bool nordSuedRot = (kfz[NORD] == KFZ_ROT && kfz[SUED] == KFZ_ROT);
  bool westOstGruen  = (kfz[WEST] == KFZ_GRUEN || kfz[OST] == KFZ_GRUEN);
  bool nordSuedGruen = (kfz[NORD] == KFZ_GRUEN || kfz[SUED] == KFZ_GRUEN);

  // Fährt eine Straße, muss die andere stehen.
  if (westOstGruen && !nordSuedRot) return false;
  if (nordSuedGruen && !westOstRot) return false;

  // Gehen Fußgänger über eine Straße, müssen dort die Autos stehen.
  if (fussWO == FUSS_GRUEN && !westOstRot)  return false;
  if (fussNS == FUSS_GRUEN && !nordSuedRot) return false;

  // Fährt der Bus, stehen Nord, Süd und die Fußgänger vor ihm.
  if (busSignal == WEISS_FREI && (!nordSuedRot || fussWO == FUSS_GRUEN)) return false;
  return true;
}

// Leuchtet ein Pfeil, müssen alle anderen stehen.
bool pfeileSicher() {
  for (byte r = 0; r < 4; r++) {
    if (!pfeilLinks[r] && !pfeilRechts[r]) continue;  // Pfeil ist aus, nichts zu prüfen
    if (fussNS != FUSS_ROT || fussWO != FUSS_ROT) return false;
    for (byte andere = 0; andere < 4; andere++) {
      if (andere != r && kfz[andere] != KFZ_ROT) return false;
    }
  }
  return true;
}

// Kommt die Bahn, fährt niemand nach Süden.
// Und die Bahn fährt nur, wenn die Autos dort Rot sehen.
bool bahnSicher() {
  if (suedarmGesperrt()) {
    if (kfz[NORD] == KFZ_GRUEN || kfz[OST] == KFZ_GRUEN || kfz[WEST] == KFZ_GRUEN) return false;
    if (pfeilRechts[WEST] || pfeilLinks[OST]) return false;
  }
  for (byte gleis = 0; gleis < 2; gleis++) {
    if (tramSignal[gleis] == WEISS_FREI && bahnLicht != LZ_ROT) return false;
  }
  return true;
}

// Alles gut? Nur wenn alle drei Prüfungen Ja sagen.
bool sollbildIstSicher() {
  return kfzSicher() && pfeileSicher() && bahnSicher();
}

// Notbremse: Alle stehen.
void failsafe() {
  for (byte r = 0; r < 4; r++) {
    kfz[r] = KFZ_ROT;
    pfeilLinks[r]  = false;
    pfeilRechts[r] = false;
  }
  fussNS = FUSS_ROT;
  fussWO = FUSS_ROT;
  countdownNS = -1;
  countdownWO = -1;
  busSignal = WEISS_HALT;
  tramSignal[0] = WEISS_HALT;
  tramSignal[1] = WEISS_HALT;
}
