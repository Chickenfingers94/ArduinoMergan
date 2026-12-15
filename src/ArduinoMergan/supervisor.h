// =============================================================
// supervisor.h – entscheidet, welcher Modus gerade gilt
// Meilenstein: M2, erweitert in M6, M7, M9   Erklärt von: TODO
//
// Was:   modusBestimmen() wählt den Modus nach Priorität.
//        modusAusfuehren() ruft den Ablauf des aktuellen Modus auf.
// Warum: Die Prioritäten (F4) stehen an genau einer Stelle:
//        Bahnübergang > RTW > Nacht > Fußgänger > Grundzustand.
//        Der Supervisor schaltet selbst KEINE LEDs.
// Anforderungen: A5.3, A6.1, A6.2, B2.7
// =============================================================
#pragma once
#include "zustand.h"
#include "kfz.h"
#include "fussgaenger.h"
#include "nacht_rtw.h"
#include "bahn.h"

// Wechselt in einen neuen Modus und startet dessen Ablauf von vorn.
void modusWechseln(Modus neuerModus) {
  modus = neuerModus;
  schritt = 0;
  schrittStart = millis();
}

// Prüft die Merk-Variablen und wählt den Modus mit der höchsten Priorität.
void modusBestimmen() {
  // TODO M9: Bahnübergang startet          -> MODUS_BAHN
  // TODO M7: rtwRichtung gesetzt           -> MODUS_RTW (B2.7: nicht über gesperrten Südarm)
  // TODO M6: nachtTasterGedrueckt          -> nachtAktiv umschalten
  //          nachtAktiv                    -> MODUS_NACHT
  // TODO M2: anforderungGemerkt im Grundzustand -> MODUS_FUSSGAENGER
}

// Führt den Ablauf des aktuellen Modus aus. Meldet ein Ablauf
// "fertig", geht es zurück in den Grundzustand.
void modusAusfuehren() {
  switch (modus) {
    case MODUS_GRUND:
      grundzustandSetzen();
      break;
    case MODUS_FUSSGAENGER:
      // TODO M2: wenn fussgaengerAblauf() fertig -> zurück in den Grundzustand
      break;
    case MODUS_NACHT:
      nachtAblauf();
      break;
    case MODUS_RTW:
      // TODO M7: wenn rtwAblauf() fertig -> zurück in den Grundzustand
      break;
    case MODUS_BAHN:
      // TODO M9: wenn bahnRaeumungAblauf() fertig -> zurück in den Grundzustand
      break;
  }
}
