// =============================================================
// sicherheit.h – letzte Prüfung vor dem Schalten (Safety Interlock)
// Meilenstein: M5                        Erklärt von: TODO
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

// true = Sollbild ist sicher und darf ausgegeben werden.
bool sollbildIstSicher() {
  // TODO M5: Beispiele für Prüfungen:
  //  - West/Ost Grün UND Nord/Süd Grün gleichzeitig?        (außer RTW-Richtung)
  //  - Fußgänger W/O Grün UND West oder Ost Kfz Grün?
  //  - ein Pfeil an, obwohl ein Konfliktstrom Grün hat?     (Konfliktmatrix)
  // TODO M9:
  //  - Nord Grün, solange suedarmGesperrt()?
  //  - Straßenbahn "Fahrt frei", obwohl Lichtzeichen nicht Rot?
  return true;
}

// Alles in den sicheren Zustand: Kfz und Fußgänger Rot, Pfeile aus,
// Bus und Straßenbahn Halt.
void failsafe() {
  // TODO M5
}
