// Block 5: Busampel
// Der Bus meldet sich an und darf dann 5 s fahren.
// Steht er an Rot, darf er 3 s vor den Autos los. VIP halt.
// Anforderungen: B1.1 bis B1.6
#pragma once
#include "config.h"
#include "zustand.h"
#include "fahrplan.h"

// Darf der Bus jetzt los?
bool busDarfFahren() {
  // Vorsprung: Alle stehen, der Bus darf zuerst.
  if (busVorlauf && zeitUm(schrittStart, ZEIT_GELB + ZEIT_SICHERHEITSZONE)) {
    return true;
  }
  // Sonst nur, wenn West Grün hat und behält.
  return kfz[WEST] == KFZ_GRUEN && modus == MODUS_WESTOST;
}

// Neues Signal zeigen und die Stoppuhr starten.
void busWechseln(WeissSignal signal) {
  busSignal = signal;
  busStart = uhrzeit;
}

void busAblauf() {
  // Nacht: Erst Halt, dann Busampel aus. Die Anmeldung ist weg, der Bus fährt einfach (E17).
  if (modus == MODUS_NACHT) {
    busAngemeldet = false;
    busSignal = WEISS_HALT;
    if (zeitUm(schrittStart, ZEIT_GELB + ZEIT_SICHERHEITSZONE)) busSignal = WEISS_AUS;
    return;
  }
  // Rettungswagen: Da wartet sogar der Bus.
  if (modus == MODUS_RTW) {
    busSignal = WEISS_HALT;
    return;
  }

  // Bus fährt. Nach 5 s ist Schluss.
  if (busSignal == WEISS_FREI) {
    if (zeitUm(busStart, ZEIT_BUS_FREI) || !busDarfFahren()) {
      busWechseln(WEISS_ERWARTEN);
    }
  } else if (busSignal == WEISS_ERWARTEN) {  // gleich ist Halt
    if (zeitUm(busStart, ZEIT_BUS_ERWARTEN)) {
      busWechseln(WEISS_HALT);
    }
  } else if (busAngemeldet && busDarfFahren() && phasenRest() >= ZEIT_BUS_FREI) {
    // Ein Bus wartet, darf los und schafft seine 5 s noch in dieser Phase.
    busAngemeldet = false;
    busWechseln(WEISS_FREI);
  } else {
    busSignal = WEISS_HALT;
  }
}
