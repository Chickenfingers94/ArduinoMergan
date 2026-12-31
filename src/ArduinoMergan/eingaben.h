// Block 1: Taster merken
// Wie ein Notizzettel: Wir schreiben auf, wer gedrückt hat.
// Was dann passiert, ist nicht unser Problem. Das macht der Supervisor.
// Anforderungen: A2.3, A4.1, A4.3, A5.1, A6.1, B1.2
#pragma once
#include "config.h"
#include "zustand.h"

// Wurde der Taster gerade neu gedrückt? Dauerdrücken bringt nichts, lol.
// HIGH heißt losgelassen, LOW heißt gedrückt.
// Das & heißt: Die Funktion darf "vorher" selbst ändern.
bool neuGedrueckt(byte pin, bool &vorher) {
  bool jetzt = digitalRead(pin);
  bool gedrueckt = (vorher == HIGH && jetzt == LOW);
  vorher = jetzt;
  return gedrueckt;
}

// So sah jeder Taster beim letzten Mal aus.
bool vorherFussWO = HIGH;
bool vorherFussNS = HIGH;
bool vorherNacht  = HIGH;
bool vorherRtw[4] = {HIGH, HIGH, HIGH, HIGH};
bool vorherBus    = HIGH;

unsigned long letzteAbfrage = 0;

// Gelb: Fußgänger wollen rüber. Bei Nacht gehen die Ampeln wieder an.
void gelbeTasterLesen() {
  if (neuGedrueckt(PIN_TASTER_FUSS_WO, vorherFussWO)) {
    nachtAktiv = false;
    // Haben sie noch gut Grün, müssen wir nichts merken. Bei 2 s schafft es keiner mehr rüber.
    if (fussWO != FUSS_GRUEN || countdownWO <= 2) {
      anforderungWO = true;
    }
  }
  if (neuGedrueckt(PIN_TASTER_FUSS_NS, vorherFussNS)) {
    nachtAktiv = false;
    if (fussNS != FUSS_GRUEN || countdownNS <= 2) {
      anforderungNS = true;
    }
  }
}

void eingabenLesen() {
  // Taster zappeln beim Drücken kurz rum (Prellen). Darum schauen wir nur alle 20 ms.
  if (!zeitUm(letzteAbfrage, ZEIT_ENTPRELLEN)) return;
  letzteAbfrage = uhrzeit;

  gelbeTasterLesen();

  // Schwarz: Nacht an oder aus
  if (neuGedrueckt(PIN_TASTER_NACHT, vorherNacht)) {
    nachtAktiv = !nachtAktiv;
  }

  // Rot: Ein Rettungswagen kommt. Ist er schon dran, zählt der Druck nicht (E14).
  for (byte r = 0; r < 4; r++) {
    if (neuGedrueckt(PIN_TASTER_RTW[r], vorherRtw[r]) && rtwRichtung != r) {
      rtwGemerkt[r] = true;
    }
  }

  // Blau: Ein Bus kommt.
  if (neuGedrueckt(PIN_TASTER_BUS, vorherBus)) {
    busAngemeldet = true;
  }
}
