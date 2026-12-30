// Block 1: Taster merken
// Wie ein Notizzettel: Wir schreiben auf, wer gedrückt hat.
// Was dann passiert, ist nicht unser Problem. Das macht der Supervisor.
// Anforderungen: A2.3, A4.1, A5.1, A6.1, B1.2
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
bool vorherAnforderung = HIGH;
bool vorherNacht       = HIGH;
bool vorherRtw[4]      = {HIGH, HIGH, HIGH, HIGH};
bool vorherBus         = HIGH;

unsigned long letzteAbfrage = 0;

void eingabenLesen() {
  // Taster zappeln beim Drücken kurz rum (Prellen). Darum schauen wir nur alle 20 ms.
  if (!zeitUm(letzteAbfrage, ZEIT_ENTPRELLEN)) return;
  letzteAbfrage = millis();

  // Gelb: Fußgänger wollen rüber. Bei Nacht gehen die Ampeln wieder an.
  if (neuGedrueckt(PIN_TASTER_ANFORDERUNG, vorherAnforderung)) {
    nachtAktiv = false;
    // Sind sie eh schon dran, müssen wir nichts merken.
    bool wirdSchonBedient = (modus == MODUS_FUSSGAENGER && schritt <= 3);
    if (!wirdSchonBedient) {
      anforderungGemerkt = true;
    }
  }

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
