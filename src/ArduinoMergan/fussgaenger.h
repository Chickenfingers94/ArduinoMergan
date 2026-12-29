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
// Entscheidung: E8 – Variante A, nur West-Ost wird unterbrochen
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

// Ablauf nach Variante A (E8). Nord-Süd bleibt die ganze Zeit Rot.
const Schritt FUSS_ABLAUF[] = {
  // dauer                     westOst      nordSued ns          wo
  { ZEIT_WARTEN_NACH_TASTER,   KFZ_GRUEN,   KFZ_ROT, FUSS_GRUEN, FUSS_ROT },    // 0: warten (E5)
  { ZEIT_GELB,                 KFZ_GELB,    KFZ_ROT, FUSS_GRUEN, FUSS_ROT },    // 1
  { ZEIT_SICHERHEITSZONE,      KFZ_ROT,     KFZ_ROT, FUSS_GRUEN, FUSS_ROT },    // 2
  { ZEIT_FUSS_GRUEN,           KFZ_ROT,     KFZ_ROT, FUSS_GRUEN, FUSS_GRUEN },  // 3: Fußgänger gehen
  { ZEIT_ROTGELB,              KFZ_ROTGELB, KFZ_ROT, FUSS_GRUEN, FUSS_ROT },    // 4
  { ZEIT_KFZ_GRUEN_MIN,        KFZ_GRUEN,   KFZ_ROT, FUSS_GRUEN, FUSS_ROT },    // 5: Mindestzeit
};
const byte FUSS_ANZAHL_SCHRITTE = sizeof(FUSS_ABLAUF) / sizeof(FUSS_ABLAUF[0]);

// Sekunden vom jetzigen Zeitpunkt bis zum Beginn von Schritt "ziel".
int sekundenBis(byte ziel) {
  unsigned long summe = 0;
  for (byte i = schritt; i < ziel; i++) {
    summe = summe + FUSS_ABLAUF[i].dauer;
  }
  unsigned long rest = summe - (millis() - schrittStart);
  return (rest + 999) / 1000;   // aufrunden: 5,2 s zeigt 6
}

// Berechnet die Zeiten für das LCD (A2.9, A2.10).
void countdownBerechnen() {
  countdownNS = -1;             // N/S bleibt immer Grün
  if (schritt < 3) {
    countdownWO = sekundenBis(3);   // Zeit bis Grün
  } else if (schritt == 3) {
    countdownWO = sekundenBis(4);   // Zeit bis Rot
  } else {
    countdownWO = -1;
  }
}

// Wird vom Supervisor aufgerufen, solange modus == MODUS_FUSSGAENGER.
// Gibt true zurück, wenn der Zyklus komplett durchgelaufen ist.
bool fussgaengerAblauf() {
  // Ist die Zeit um, kommt die nächste Zeile der Tabelle dran.
  if (zeitUm(schrittStart, FUSS_ABLAUF[schritt].dauer)) {
    schritt++;
    schrittStart = millis();
  }
  if (schritt >= FUSS_ANZAHL_SCHRITTE) {
    return true;   // Tabelle zu Ende
  }

  // Aktuelle Zeile ins Sollbild schreiben
  westOstSetzen(FUSS_ABLAUF[schritt].westOst);
  nordSuedSetzen(FUSS_ABLAUF[schritt].nordSued);
  fussNS = FUSS_ABLAUF[schritt].ns;
  fussWO = FUSS_ABLAUF[schritt].wo;
  countdownBerechnen();
  return false;
}
