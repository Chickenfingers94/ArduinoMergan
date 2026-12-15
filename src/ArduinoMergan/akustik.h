// =============================================================
// akustik.h – Blindenampel (Buzzer)
// Meilenstein: M4                        Erklärt von: TODO
//
// Was:   Fußgänger Rot  -> langsames Tacken (1 Ton pro Sekunde)
//        Fußgänger Grün -> schnelles Tacken (4 Töne pro Sekunde)
//        Nacht / Ampel aus -> still
// Warum: Ohne delay(): Der Ton wird über millis() an- und ausgeschaltet,
//        damit der Rest des Programms weiterläuft.
// Offen: Buzzer-Typ in Velxio prüfen (tone() oder digitalWrite)
// Anforderungen: A2.12–A2.15
// =============================================================
#pragma once
#include "config.h"
#include "zustand.h"

// Steuert einen Buzzer passend zum Signal seiner Fußgängergruppe.
void buzzerTakten(byte pin, FussSignal signal) {
  // TODO M4: Takt aus TAKT_AKUSTIK_ROT bzw. TAKT_AKUSTIK_GRUEN wählen,
  //          am Anfang jedes Takts DAUER_TON lang Ton an, sonst aus
}

void akustikAblauf() {
  // TODO M4: buzzerTakten() für N/S und W/O aufrufen
}
