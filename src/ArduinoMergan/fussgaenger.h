// =============================================================
// fussgaenger.h – Fußgängerzyklus als Phasentabelle
// Meilenstein: M2 (Ablauf), M3 (Countdown)   Erklärt von: TODO
//
// Was:   Nach einer Anforderung wird diese Tabelle Zeile für Zeile
//        abgearbeitet. Jede Zeile = ein Schritt mit fester Dauer.
// Warum: Die Tabelle im Code sieht aus wie die Tabelle in
//        docs/zeitablauf.md. Eine Zeitänderung ist eine Zahl, und man
//        sieht auf einen Blick, was in jedem Schritt leuchtet.
// Anforderungen: A2.2, A2.5, A2.6, A2.9, A2.10
// Offen: Entscheidung E8 (Variante A oder B) bestimmt den Inhalt!
// =============================================================
#pragma once
#include "config.h"
#include "zustand.h"
#include "kfz.h"

// Ein Schritt im Fußgängerzyklus
struct Schritt {
  unsigned long dauer;   // ms
  KfzSignal westOst;
  KfzSignal nordSued;
  FussSignal ns;
  FussSignal wo;
};

// TODO M2: Tabelle nach Entscheidung E8 aus docs/zeitablauf.md übernehmen.
// Die eine Zeile hier ist nur ein Platzhalter (= Grundzustand),
// damit das Programm schon kompiliert.
const Schritt FUSS_ABLAUF[] = {
  // dauer                     westOst    nordSued  ns          wo
  { ZEIT_WARTEN_NACH_TASTER,   KFZ_GRUEN, KFZ_ROT,  FUSS_GRUEN, FUSS_ROT },
};
const byte FUSS_ANZAHL_SCHRITTE = sizeof(FUSS_ABLAUF) / sizeof(FUSS_ABLAUF[0]);

// Wird vom Supervisor aufgerufen, solange modus == MODUS_FUSSGAENGER.
// Gibt true zurück, wenn der Zyklus komplett durchgelaufen ist.
bool fussgaengerAblauf() {
  // TODO M2: aktuelle Zeile ins Sollbild schreiben;
  //          wenn zeitUm(schrittStart, dauer): nächste Zeile;
  //          nach der letzten Zeile: true zurückgeben
  // TODO M3: countdownNS / countdownWO berechnen
  return false;
}
