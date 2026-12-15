// =============================================================
// supervisor.h – entscheidet, welcher Modus gerade gilt
// Meilenstein: M2, erweitert in M6, M7, M9   Erklärt von: TODO
//
// Was:   modusBestimmen() wählt den Modus nach Priorität.
//        modusAusfuehren() ruft den Ablauf des aktuellen Modus auf.
// Warum: Die Prioritäten (E4) stehen an genau einer Stelle:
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
// Ist der Modus schon aktiv, passiert nichts – sonst würde der Ablauf
// in jedem loop() wieder bei Schritt 0 anfangen.
void modusWechseln(Modus neuerModus) {
  if (neuerModus == modus) return;
  modus = neuerModus;
  schritt = 0;
  schrittStart = millis();
}

// Prüft die Merk-Variablen und wählt den Modus mit der höchsten Priorität.
void modusBestimmen() {
  // Reihenfolge = Priorität (E4). Die erste zutreffende Regel gewinnt.
  // TODO M9: Bahn schließt (bahnSchritt > 0) und nicht Nacht -> MODUS_BAHN (E12)
  //          Läuft gerade der Fußgängerzyklus, anforderungGemerkt wieder setzen (E11)
  // TODO M7: rtwRichtung gesetzt              -> MODUS_RTW (wartet wegen E13 auf die Bahn)
  // TODO M6: nachtTasterGedrueckt verarbeiten -> nachtAktiv umschalten
  //          nachtAktiv                       -> MODUS_NACHT
  //          (Anforderungstaster bei Nacht beendet die Nacht, A4.3)
  // TODO M2: anforderungGemerkt im Grundzustand -> MODUS_FUSSGAENGER,
  //          anforderungGemerkt beim Start löschen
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
