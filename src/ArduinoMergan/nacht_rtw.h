// Block 4b: Rettungswagen (RTW) und Block 4c: Nacht
// Anforderungen: A4.1 bis A4.4, A5.1 bis A5.4, A6.2
#pragma once
#include "config.h"
#include "zustand.h"
#include "kfz.h"

// 4c: Alle Autoampeln blinken gelb. Fußgängerampeln pennen.
void nachtAblauf() {
  // Erst halten alle sicher an, dann geht das Blinken los (E12).
  if (!zeitUm(schrittStart, ZEIT_GELB + ZEIT_SICHERHEITSZONE)) {
    fussgaengerRotSetzen();
    umschaltenAuf(false, false, false, false);
    return;
  }
  // Eine halbe Sekunde an, eine halbe Sekunde aus.
  // Die Uhr zählt halbe Sekunden: gerade Zahl an, ungerade Zahl aus.
  bool gelbAn = (uhrzeit / ZEIT_BLINKEN) % 2 == 0;
  KfzSignal signal = KFZ_AUS;
  if (gelbAn) {
    signal = KFZ_GELB;
  }
  westOstSetzen(signal);
  nordSuedSetzen(signal);
  fussNS = FUSS_AUS;
  fussWO = FUSS_AUS;
}

// 4b: Tatütata! Nur der Rettungswagen bekommt Grün, alle anderen warten.
void rtwAblauf() {
  fussgaengerRotSetzen();
  umschaltenAuf(rtwRichtung == NORD, rtwRichtung == OST,
                rtwRichtung == SUED, rtwRichtung == WEST);
}
