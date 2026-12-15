// =============================================================
// nacht_rtw.h – Nachtschaltung und Rettungswagen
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

// Nacht: alle Kfz-Ampeln blinken gelb, Fußgänger aus, Pfeile aus.
void nachtAblauf() {
  // TODO M6: im Takt ZEIT_BLINKEN zwischen KFZ_GELB und KFZ_AUS wechseln,
  //          fussNS/fussWO = FUSS_AUS, keine Countdowns
}

// RTW: nur rtwRichtung bekommt Grün, alles andere Rot.
// Grüne Ampeln laufen vorher über Gelb und Sicherheitszone auf Rot (A6.2).
// Gibt true zurück, wenn die Sonderschaltung beendet ist.
bool rtwAblauf() {
  // TODO M7: Schritte: andere Ampeln Gelb -> Sicherheitszone ->
  //          RTW-Richtung Rot-Gelb -> Grün für ZEIT_RTW_GRUEN (E14);
  //          am Ende rtwRichtung = KEINE_RICHTUNG
  return false;
}
