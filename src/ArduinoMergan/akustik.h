// Block 7: Buzzer für blinde Menschen
// Langsames Ticken: warten. Schnelles Ticken: rüber da.
// Anforderungen: A2.12 bis A2.15
#pragma once
#include "config.h"
#include "zustand.h"

// Lässt einen Buzzer passend zur Ampel ticken.
void buzzerTakten(byte pin, FussSignal signal) {
  if (signal == FUSS_AUS || (nachtAktiv && signal != FUSS_GRUEN)) {
    digitalWrite(pin, LOW);  // nachts Ruhe. Nur wer noch rübergeht, hört es zu Ende
    return;
  }

  unsigned long takt = TAKT_AKUSTIK_ROT;
  if (signal == FUSS_GRUEN) {
    takt = TAKT_AKUSTIK_GRUEN;
  }

  // Am Anfang jedes Takts ist der Ton 50 ms an, dann ist Pause.
  bool tonAn = (uhrzeit % takt) < DAUER_TON;
  digitalWrite(pin, tonAn);
}

void akustikAblauf() {
  buzzerTakten(PIN_BUZZER_NS, fussNS);
  buzzerTakten(PIN_BUZZER_WO, fussWO);
}
