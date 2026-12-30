// =============================================================
// nacht_rtw.h – Nachtschaltung und Rettungswagen
// Block 4b und 4c im Diagramm (README.md)
// Meilenstein: M6 (Nacht), M7 (RTW)       Erklärt von: TODO
//
// Was:   Die beiden Sonderbetriebsarten der Kreuzung.
// Warum: Beide ersetzen den Normalbetrieb komplett und werden vom
//        Supervisor nach Priorität ausgewählt (E4).
// Anforderungen: A4.1–A4.4, A5.1–A5.4, A6.2
// =============================================================
#pragma once
#include "config.h"
#include "zustand.h"
#include "kfz.h"

// Nacht: alle Kfz-Ampeln blinken gelb, Fußgängerampeln aus (A4.2).
void nachtAblauf() {
  // millis() / 500 zählt jede halbe Sekunde eins weiter: gerade = an, ungerade = aus.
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

// RTW: nur rtwRichtung bekommt Grün, alles andere Rot (A5.2).
// Grüne Ampeln laufen vorher über Gelb auf Rot (A6.2).
// Gibt true zurück, wenn die Sonderschaltung beendet ist (E14).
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
