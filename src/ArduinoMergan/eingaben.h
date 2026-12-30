// =============================================================
// eingaben.h – Taster lesen und Tastendrücke merken
// Block 1 im Diagramm (README.md)
// Meilenstein: M2, M6, M7, M8            Erklärt von: TODO
//
// Was:   Erkennt, wann ein Taster NEU gedrückt wurde, und setzt die
//        passende Merk-Variable aus zustand.h.
// Warum: Der Taster soll nur kurz gedrückt werden müssen (A2.3), und
//        eine Anforderung darf während Nacht oder RTW nicht verloren
//        gehen (A6.1). Deshalb merken wir uns den Druck, statt bei
//        jedem loop() nur zu schauen, ob der Taster gerade unten ist.
// Wie:   Flankenerkennung: Ein Druck zählt nur beim Wechsel von
//        HIGH (losgelassen) nach LOW (gedrückt, wegen INPUT_PULLUP).
//        Entprellen: Ein Taster flattert beim Drücken wenige ms lang.
//        Wir schauen nur alle 20 ms hin und sehen das Flattern nicht.
// Anforderungen: A2.3, A4.1, A5.1, A6.1, B1.2
// =============================================================
#pragma once
#include "config.h"
#include "zustand.h"

// Liefert true, wenn der Taster an "pin" seit der letzten Abfrage
// (vor etwa 20 ms) neu gedrückt wurde. "vorher" ist sein Zustand von damals.
// Das & bedeutet: Die Funktion ändert die übergebene Variable selbst.
bool neuGedrueckt(byte pin, bool &vorher) {
  bool jetzt = digitalRead(pin);
  bool gedrueckt = (vorher == HIGH && jetzt == LOW);
  vorher = jetzt;
  return gedrueckt;
}

// Zustand jedes Tasters bei der letzten Abfrage (HIGH = losgelassen)
bool vorherAnforderung = HIGH;
bool vorherNacht       = HIGH;
bool vorherRtw[4]      = {HIGH, HIGH, HIGH, HIGH};
bool vorherBus         = HIGH;

unsigned long letzteAbfrage = 0;

void eingabenLesen() {
  if (!zeitUm(letzteAbfrage, ZEIT_ENTPRELLEN)) return;
  letzteAbfrage = millis();

  // Gelb: Fußgänger wollen queren (A2.3). Bei Nacht schaltet der Druck
  // außerdem die Ampeln wieder ein (A4.3, E16).
  if (neuGedrueckt(PIN_TASTER_ANFORDERUNG, vorherAnforderung)) {
    nachtAktiv = false;
    // Bis Schritt 3 (Fußgänger Grün) wird der Druck schon bedient.
    bool wirdSchonBedient = (modus == MODUS_FUSSGAENGER && schritt <= 3);
    if (!wirdSchonBedient) {
      anforderungGemerkt = true;
    }
  }

  // Schwarz: Nachtmodus ein oder aus (A4.1)
  if (neuGedrueckt(PIN_TASTER_NACHT, vorherNacht)) {
    nachtAktiv = !nachtAktiv;
  }

  // Rot: RTW aus einer Richtung (A5.1). Ein Doppeldruck für dieselbe
  // Richtung zählt nicht. Erst wenn der RTW schon Grün hat (nach dem
  // Umschalten), bedeutet ein neuer Druck: noch ein RTW (E14).
  bool rtwHatGruen = (modus == MODUS_RTW && zeitUm(schrittStart, ZEIT_UMSCHALTEN));
  for (byte r = 0; r < 4; r++) {
    if (neuGedrueckt(PIN_TASTER_RTW[r], vorherRtw[r])) {
      if (rtwRichtung != r || rtwHatGruen) {
        rtwGemerkt[r] = true;
      }
    }
  }

  // Blau: Bus meldet sich an (B1.2)
  if (neuGedrueckt(PIN_TASTER_BUS, vorherBus)) {
    busAngemeldet = true;
  }
}
