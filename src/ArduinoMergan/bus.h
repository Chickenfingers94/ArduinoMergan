// =============================================================
// bus.h – Busampel in der Westzufahrt (B1)
// Block 5 im Diagramm (README.md)
// Meilenstein: M8                        Erklärt von: TODO
//
// Was:   Eigener kleiner Ablauf: Halt -> (Anmeldung) -> Fahrt frei 5 s
//        -> Halt zu erwarten 2 s -> Halt.
// Warum: Der Bus hängt an der Westampel, hat aber eigene Zeiten und
//        einen Vorlauf von 3 s (B1.4).
// Anforderungen: B1.1–B1.6
// =============================================================
#pragma once
#include "config.h"
#include "zustand.h"
#include "fussgaenger.h"

// Darf der Bus jetzt fahren?
bool busDarfFahren() {
  // Vorlauf: Alles andere ist schon Rot, West wartet noch (B1.4)
  if (busVorlauf && zeitUm(schrittStart, ZEIT_GELB + ZEIT_SICHERHEITSZONE)) {
    return true;
  }
  // Sonst nur, wenn West Grün zeigt und auch Grün bleibt. Im Zyklus ist das
  // erst im letzten Schritt so; davor reicht die Zeit für den Bus nicht.
  bool westBleibtGruen = (modus == MODUS_GRUND)
                      || (modus == MODUS_FUSSGAENGER && schritt == FUSS_ANZAHL_SCHRITTE - 1);
  return kfz[WEST] == KFZ_GRUEN && westBleibtGruen;
}

// Schaltet die Busampel um und merkt sich den Zeitpunkt.
void busWechseln(WeissSignal signal) {
  busSignal = signal;
  busStart = millis();
}

void busAblauf() {
  // Nacht: aus, RTW: Halt (B1.6). Die Anmeldung bleibt gemerkt (E17).
  if (modus == MODUS_NACHT) {
    busSignal = WEISS_AUS;
    return;
  }
  if (modus == MODUS_RTW) {
    busSignal = WEISS_HALT;
    return;
  }

  if (busSignal == WEISS_FREI) {
    // Nach 5 s ist Schluss, oder früher, wenn der Bahnübergang schließt
    if (zeitUm(busStart, ZEIT_BUS_FREI) || !busDarfFahren()) {
      busWechseln(WEISS_ERWARTEN);
    }
  } else if (busSignal == WEISS_ERWARTEN) {
    if (zeitUm(busStart, ZEIT_BUS_ERWARTEN)) {
      busWechseln(WEISS_HALT);
      busVorlauf = false;   // der Bus ist durch
    }
  } else if (busAngemeldet && busDarfFahren()) {
    busAngemeldet = false;
    busWechseln(WEISS_FREI);
  } else {
    busSignal = WEISS_HALT;
  }
}
