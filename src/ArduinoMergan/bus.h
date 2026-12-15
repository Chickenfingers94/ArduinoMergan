// =============================================================
// bus.h – Busampel in der Westzufahrt (B1)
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

void busAblauf() {
  // TODO M8: Nacht -> WEISS_AUS, RTW -> WEISS_HALT (B1.6)
  // TODO M8: angemeldet und West Grün (oder 3 s davor) -> Fahrt frei
  // TODO M8: nach ZEIT_BUS_FREI -> Halt zu erwarten, nach ZEIT_BUS_ERWARTEN -> Halt
}
