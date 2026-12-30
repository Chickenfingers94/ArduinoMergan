// =============================================================
// sicherheit.h – letzte Prüfung vor dem Schalten (Safety Interlock)
// Block 6 im Diagramm (README.md)
// Meilenstein: M5, M8, M9                Erklärt von: TODO
//
// Was:   Prüft das fertige Sollbild auf gefährliche Kombinationen.
//        Ist etwas unsicher, schaltet failsafe() alles auf Rot.
// Warum: Selbst wenn ein Ablauf einen Fehler enthält, sollen nie zwei
//        Konfliktströme gleichzeitig Grün zeigen. Lieber steht die
//        Kreuzung kurz still als dass Unfälle möglich sind.
// Anforderungen: A3.3, B2.3, B2.5
// =============================================================
#pragma once
#include "zustand.h"
#include "bahn.h"

// West-Ost und Nord-Süd dürfen nie gleichzeitig fahren. Prüft auch
// Fußgänger und Bus gegen den Querverkehr.
bool kfzSicher() {
  bool westOstRot  = (kfz[WEST] == KFZ_ROT && kfz[OST] == KFZ_ROT);
  bool nordSuedRot = (kfz[NORD] == KFZ_ROT && kfz[SUED] == KFZ_ROT);
  bool westOstGruen  = (kfz[WEST] == KFZ_GRUEN || kfz[OST] == KFZ_GRUEN);
  bool nordSuedGruen = (kfz[NORD] == KFZ_GRUEN || kfz[SUED] == KFZ_GRUEN);

  if (westOstGruen && !nordSuedRot) return false;
  if (nordSuedGruen && !westOstRot) return false;

  // Fußgänger Grün: Die Straße, die sie überqueren, muss Rot haben (A2.5).
  if (fussWO == FUSS_GRUEN && !westOstRot)  return false;
  if (fussNS == FUSS_GRUEN && !nordSuedRot) return false;

  // Der Bus kommt aus Westen: Nord-Süd und die Überwege W/O müssen Rot haben.
  if (busSignal == WEISS_FREI && (!nordSuedRot || fussWO == FUSS_GRUEN)) return false;
  return true;
}

// Ein Pfeil darf nur leuchten, wenn alle anderen Zufahrten und alle
// Fußgänger Rot haben (A3.3). Das ist strenger als nötig, aber einfach.
bool pfeileSicher() {
  for (byte r = 0; r < 4; r++) {
    if (!pfeilLinks[r] && !pfeilRechts[r]) continue;   // Pfeil aus: nichts zu prüfen
    if (fussNS != FUSS_ROT || fussWO != FUSS_ROT) return false;
    for (byte andere = 0; andere < 4; andere++) {
      if (andere != r && kfz[andere] != KFZ_ROT) return false;
    }
  }
  return true;
}

// Am Bahnübergang: Niemand fährt in den gesperrten Südarm (B2.5),
// und die Bahn fährt nur, wenn die Lichtzeichen Rot zeigen (B2.3).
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

// true = Sollbild ist sicher und darf ausgegeben werden.
bool sollbildIstSicher() {
  return kfzSicher() && pfeileSicher() && bahnSicher();
}

// Alles in den sicheren Zustand: Kfz und Fußgänger Rot, Pfeile aus,
// Bus und Straßenbahn Halt.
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
