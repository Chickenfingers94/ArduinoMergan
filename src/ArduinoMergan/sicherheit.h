// Block 6: Sicher?
// Der Türsteher. Er checkt den Wunschzettel, bevor eine Lampe angeht.
// Gefällt ihm was nicht, wird alles Rot.
// Anforderungen: A3.3, B2.3, B2.5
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

// Leuchtet ein Pfeil, müssen alle stehen, die in die Quere kommen.
bool pfeileSicher() {
  // Links aus Nord/Süd passt zu rechts aus Ost/West (Gruppe A) und umgekehrt (Gruppe B).
  bool gruppeA = pfeilLinks[NORD] || pfeilRechts[OST] || pfeilRechts[WEST];
  bool gruppeB = pfeilRechts[NORD] || pfeilLinks[OST] || pfeilLinks[WEST];
  bool ausSued = pfeilLinks[SUED] || pfeilRechts[SUED];
  if (!gruppeA && !gruppeB && !ausSued) return true;  // alles aus, nichts zu prüfen

  if (kfz[NORD] != KFZ_ROT || kfz[OST] != KFZ_ROT || kfz[WEST] != KFZ_ROT) return false;
  if (fussNS != FUSS_ROT || fussWO != FUSS_ROT || busSignal != WEISS_HALT) return false;

  // Hat Süd selbst Grün, dürfen nur die Pfeile von Süd leuchten.
  if (kfz[SUED] != KFZ_ROT) return !gruppeA && !gruppeB;
  return !(gruppeA && (gruppeB || pfeilRechts[SUED])) && !(gruppeB && pfeilLinks[SUED]);
}

// Kommt die Bahn, fährt niemand nach Süden.
// Und die Bahn fährt nur, wenn die Autos dort Rot sehen.
bool bahnSicher() {
  bool nachSueden = (kfz[NORD] == KFZ_GRUEN || pfeilLinks[OST] || pfeilRechts[WEST]);
  if (suedarmGesperrt() && nachSueden) return false;
  for (byte gleis = 0; gleis < 2; gleis++) {
    if (tramSignal[gleis] == WEISS_FREI && bahnLicht != LZ_ROT) return false;
  }
  return true;
}

// Alles gut? Nur wenn alle drei Prüfungen Ja sagen.
bool sollbildIstSicher() {
  return kfzSicher() && pfeileSicher() && bahnSicher();
}

// Notbremse: Keiner bewegt sich!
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
