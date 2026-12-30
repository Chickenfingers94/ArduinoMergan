// Block 5: Busampel
// Der Bus meldet sich an und darf dann 5 s fahren.
// Muss er vor Rot warten, darf er 3 s vor den Autos los.
// Anforderungen: B1.1 bis B1.6
// Erklärt von: TODO
#pragma once
#include "config.h"
#include "zustand.h"
#include "fussgaenger.h"

// Darf der Bus jetzt los?
bool busDarfFahren() {
  // Vorsprung: Alle stehen, der Bus darf zuerst.
  if (busVorlauf && zeitUm(schrittStart, ZEIT_GELB + ZEIT_SICHERHEITSZONE)) {
    return true;
  }
  // Sonst nur, wenn West Grün hat und es noch lange genug bleibt.
  bool westBleibtGruen = (modus == MODUS_GRUND)
                      || (modus == MODUS_FUSSGAENGER && schritt == FUSS_ANZAHL_SCHRITTE - 1);
  return kfz[WEST] == KFZ_GRUEN && westBleibtGruen;
}

// Neues Signal zeigen und die Stoppuhr starten.
void busWechseln(WeissSignal signal) {
  busSignal = signal;
  busStart = millis();
}

void busAblauf() {
  // Nacht: Busampel aus. Der Bus bleibt aber gemerkt (E17).
  if (modus == MODUS_NACHT) {
    busSignal = WEISS_AUS;
    return;
  }
  // Rettungswagen: Der Bus wartet.
  if (modus == MODUS_RTW) {
    busSignal = WEISS_HALT;
    return;
  }

  // Bus fährt. Nach 5 s ist Schluss, oder früher, wenn die Bahn kommt.
  if (busSignal == WEISS_FREI) {
    if (zeitUm(busStart, ZEIT_BUS_FREI) || !busDarfFahren()) {
      busWechseln(WEISS_ERWARTEN);
    }
  } else if (busSignal == WEISS_ERWARTEN) {  // gleich ist Halt
    if (zeitUm(busStart, ZEIT_BUS_ERWARTEN)) {
      busWechseln(WEISS_HALT);
      busVorlauf = false;  // der Bus ist durch
    }
  } else if (busAngemeldet && busDarfFahren()) {  // ein Bus wartet und darf los
    busAngemeldet = false;
    busWechseln(WEISS_FREI);
  } else {
    busSignal = WEISS_HALT;
  }
}
