// =============================================================
// eingaben.h – Taster lesen und Tastendrücke merken
// Meilenstein: M2                        Erklärt von: TODO
//
// Was:   Erkennt, wann ein Taster NEU gedrückt wurde, und setzt die
//        passende Merk-Variable aus zustand.h.
// Warum: Der Taster soll nur kurz gedrückt werden müssen (A2.3), und
//        eine Anforderung darf während Nacht oder RTW nicht verloren
//        gehen (A6.1). Deshalb merken wir uns den Druck, statt bei
//        jedem loop() nur zu schauen, ob der Taster gerade unten ist.
// Wie:   Flankenerkennung: Ein Druck zählt nur beim Wechsel von
//        HIGH (losgelassen) nach LOW (gedrückt, wegen INPUT_PULLUP).
// Anforderungen: A2.3, A4.1, A5.1, A6.1, B1.2
// =============================================================
#pragma once
#include "config.h"
#include "zustand.h"

// Liefert true genau in dem loop()-Durchlauf, in dem der Taster an
// "pin" von losgelassen auf gedrückt wechselt.
// "vorher" ist der gespeicherte Zustand aus dem letzten Durchlauf.
bool neuGedrueckt(byte pin, bool &vorher) {
  bool jetzt = digitalRead(pin);
  bool gedrueckt = (vorher == HIGH && jetzt == LOW);
  vorher = jetzt;
  return gedrueckt;
}

// Zustand jedes Tasters aus dem letzten loop()-Durchlauf (HIGH = losgelassen)
bool vorherAnforderung = HIGH;
bool vorherNacht       = HIGH;
bool vorherRtw[4]      = {HIGH, HIGH, HIGH, HIGH};
bool vorherBus         = HIGH;

void eingabenLesen() {
  if (neuGedrueckt(PIN_TASTER_ANFORDERUNG, vorherAnforderung)) {
    // Bis Schritt 3 (Fußgänger Grün) wird der Druck schon bedient.
    // Das fängt auch das Prellen des Tasters ab.
    bool wirdSchonBedient = (modus == MODUS_FUSSGAENGER && schritt <= 3);
    if (!wirdSchonBedient) {
      anforderungGemerkt = true;
    }
  }
  // TODO M6: Nachttaster        -> nachtTasterGedrueckt = true
  // TODO M7: RTW-Taster         -> rtwRichtung = NORD / OST / SUED / WEST
  // TODO M8: Bustaster          -> busAngemeldet = true
}
