// =============================================================
// ausgaben.h – Pins einrichten und das Sollbild auf die LEDs schreiben
// Block 7 im Diagramm (README.md)
// Meilenstein: M1, M5, M8, M9            Erklärt von: TODO
//
// Was:   pinsEinrichten() stellt alle Pins ein (einmal in setup()).
//        ausgabenSchreiben() setzt jede LED passend zum Sollbild.
// Warum: Dies ist die EINZIGE Stelle, an der LEDs geschaltet werden.
//        Ein Fehler in der Anzeige liegt also entweder im Sollbild
//        oder hier – nirgendwo sonst.
// Anforderungen: A1.3
// =============================================================
#pragma once
#include "config.h"
#include "zustand.h"

// Stellt alle LED- und Buzzer-Pins auf OUTPUT.
void ausgaengeEinrichten() {
  // Je Richtung (N, O, S, W): 3 Kfz-LEDs und 2 Pfeile
  for (byte r = 0; r < 4; r++) {
    pinMode(PIN_KFZ_ROT[r], OUTPUT);
    pinMode(PIN_KFZ_GELB[r], OUTPUT);
    pinMode(PIN_KFZ_GRUEN[r], OUTPUT);
    pinMode(PIN_PFEIL_LINKS[r], OUTPUT);
    pinMode(PIN_PFEIL_RECHTS[r], OUTPUT);
  }

  // Fußgängerampeln und Buzzer (je 2 Gruppen, E3)
  pinMode(PIN_FUSS_NS_ROT, OUTPUT);
  pinMode(PIN_FUSS_NS_GRUEN, OUTPUT);
  pinMode(PIN_FUSS_WO_ROT, OUTPUT);
  pinMode(PIN_FUSS_WO_GRUEN, OUTPUT);
  pinMode(PIN_BUZZER_NS, OUTPUT);
  pinMode(PIN_BUZZER_WO, OUTPUT);

  // Busampel (B1) und Lichtzeichen am Bahnübergang (B2)
  pinMode(PIN_BUS_HALT, OUTPUT);
  pinMode(PIN_BUS_ERWARTEN, OUTPUT);
  pinMode(PIN_BUS_FREI, OUTPUT);
  pinMode(PIN_BAHN_GELB, OUTPUT);
  pinMode(PIN_BAHN_ROT, OUTPUT);

  // Straßenbahnsignale: 0 = Gleis West, 1 = Gleis Ost
  for (byte gleis = 0; gleis < 2; gleis++) {
    pinMode(PIN_TRAM_HALT[gleis], OUTPUT);
    pinMode(PIN_TRAM_ERWARTEN[gleis], OUTPUT);
    pinMode(PIN_TRAM_FREI[gleis], OUTPUT);
  }
}

// Stellt alle Taster auf INPUT_PULLUP: losgelassen = HIGH, gedrückt = LOW.
void tasterEinrichten() {
  pinMode(PIN_TASTER_ANFORDERUNG, INPUT_PULLUP);
  pinMode(PIN_TASTER_NACHT, INPUT_PULLUP);
  pinMode(PIN_TASTER_BUS, INPUT_PULLUP);
  for (byte r = 0; r < 4; r++) {
    pinMode(PIN_TASTER_RTW[r], INPUT_PULLUP);
  }
}

// Wird einmal in setup() aufgerufen.
void pinsEinrichten() {
  ausgaengeEinrichten();
  tasterEinrichten();
}

// Schaltet eine Kfz-Ampel passend zu ihrem Signalbild (Abbildung 3).
void kfzAmpelSchreiben(byte richtung) {
  KfzSignal signal = kfz[richtung];

  // Welche Lampe leuchtet bei welchem Signalbild?
  // Bei Rot-Gelb sind zwei Lampen an, bei KFZ_AUS keine.
  bool rot   = (signal == KFZ_ROT  || signal == KFZ_ROTGELB);
  bool gelb  = (signal == KFZ_GELB || signal == KFZ_ROTGELB);
  bool gruen = (signal == KFZ_GRUEN);

  // true schaltet den Pin auf HIGH (LED an), false auf LOW (LED aus)
  digitalWrite(PIN_KFZ_ROT[richtung], rot);
  digitalWrite(PIN_KFZ_GELB[richtung], gelb);
  digitalWrite(PIN_KFZ_GRUEN[richtung], gruen);
}

// Schaltet ein weißes Signal für Bus oder Straßenbahn (Abbildung 2b).
void weissSchreiben(WeissSignal signal, byte pinHalt, byte pinErwarten, byte pinFrei) {
  digitalWrite(pinHalt,     signal == WEISS_HALT);
  digitalWrite(pinErwarten, signal == WEISS_ERWARTEN);
  digitalWrite(pinFrei,     signal == WEISS_FREI);
}

// Schreibt das komplette Sollbild auf alle Ausgänge.
void ausgabenSchreiben() {
  for (byte r = 0; r < 4; r++) {
    kfzAmpelSchreiben(r);
    digitalWrite(PIN_PFEIL_LINKS[r],  pfeilLinks[r]);
    digitalWrite(PIN_PFEIL_RECHTS[r], pfeilRechts[r]);
  }

  // Fußgängerampeln
  digitalWrite(PIN_FUSS_NS_ROT,   fussNS == FUSS_ROT);
  digitalWrite(PIN_FUSS_NS_GRUEN, fussNS == FUSS_GRUEN);
  digitalWrite(PIN_FUSS_WO_ROT,   fussWO == FUSS_ROT);
  digitalWrite(PIN_FUSS_WO_GRUEN, fussWO == FUSS_GRUEN);

  // Busampel (B1)
  weissSchreiben(busSignal, PIN_BUS_HALT, PIN_BUS_ERWARTEN, PIN_BUS_FREI);

  // Bahnübergang: Andreaskreuze und die Signale beider Gleise (B2)
  digitalWrite(PIN_BAHN_GELB, bahnLicht == LZ_GELB);
  digitalWrite(PIN_BAHN_ROT,  bahnLicht == LZ_ROT);
  for (byte gleis = 0; gleis < 2; gleis++) {
    weissSchreiben(tramSignal[gleis], PIN_TRAM_HALT[gleis],
                   PIN_TRAM_ERWARTEN[gleis], PIN_TRAM_FREI[gleis]);
  }
}
