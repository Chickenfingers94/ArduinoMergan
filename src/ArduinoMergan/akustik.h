// =============================================================
// akustik.h – Blindenampel (Buzzer)
// Block 7 im Diagramm (README.md)
// Meilenstein: M4                        Erklärt von: TODO
//
// Was:   Fußgänger Rot  -> langsames Tacken (1 Ton pro Sekunde)
//        Fußgänger Grün -> schnelles Tacken (4 Töne pro Sekunde)
//        Nacht / Ampel aus -> still
// Warum: Ohne delay(): Der Ton wird über millis() an- und ausgeschaltet,
//        damit der Rest des Programms weiterläuft.
// digitalWrite statt tone(), weil tone() nur einen Pin gleichzeitig kann.
// Anforderungen: A2.12–A2.15
// =============================================================
#pragma once
#include "config.h"
#include "zustand.h"

// Steuert einen Buzzer passend zum Signal seiner Fußgängergruppe.
void buzzerTakten(byte pin, FussSignal signal) {
  if (signal == FUSS_AUS) {
    digitalWrite(pin, LOW);   // Nacht: still (A2.15)
    return;
  }

  unsigned long takt = TAKT_AKUSTIK_ROT;
  if (signal == FUSS_GRUEN) {
    takt = TAKT_AKUSTIK_GRUEN;
  }

  // millis() % takt zählt immer wieder von 0 bis takt.
  // Nur die ersten 50 ms davon ist der Ton an.
  bool tonAn = (millis() % takt) < DAUER_TON;
  digitalWrite(pin, tonAn);
}

void akustikAblauf() {
  buzzerTakten(PIN_BUZZER_NS, fussNS);
  buzzerTakten(PIN_BUZZER_WO, fussWO);
}
