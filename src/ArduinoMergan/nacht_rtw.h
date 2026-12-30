// Block 4b: Rettungswagen (RTW) und Block 4c: Nacht
// Anforderungen: A4.1 bis A4.4, A5.1 bis A5.4, A6.2
// Erklärt von: TODO
#pragma once
#include "config.h"
#include "zustand.h"
#include "kfz.h"

// 4c: Alle Autoampeln blinken gelb. Die Fußgängerampeln sind aus.
void nachtAblauf() {
  // Eine halbe Sekunde an, eine halbe Sekunde aus.
  // Die Uhr zählt halbe Sekunden: gerade Zahl an, ungerade Zahl aus.
  bool gelbAn = (millis() / ZEIT_BLINKEN) % 2 == 0;
  KfzSignal signal = KFZ_AUS;
  if (gelbAn) {
    signal = KFZ_GELB;
  }
  westOstSetzen(signal);
  nordSuedSetzen(signal);
  fussNS = FUSS_AUS;
  fussWO = FUSS_AUS;
}

// 4b: Nur der Rettungswagen bekommt Grün, alle anderen warten.
// Nach 14 s ist er durch, dann sagt die Funktion true (E14).
bool rtwAblauf() {
  fussgaengerRotSetzen();
  umschaltenAuf(rtwRichtung == NORD, rtwRichtung == OST,
                rtwRichtung == SUED, rtwRichtung == WEST);

  if (zeitUm(schrittStart, ZEIT_UMSCHALTEN + ZEIT_RTW_GRUEN)) {
    rtwRichtung = KEINE_RICHTUNG;
    return true;
  }
  return false;
}
