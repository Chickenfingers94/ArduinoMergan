// Block 7: Ausgabe
// Nur diese Datei schaltet LEDs. Sie macht aus dem Wunschzettel echtes Licht.
// Anforderungen: A1.3
#pragma once
#include "config.h"
#include "zustand.h"

// Alle LEDs und Buzzer sind Ausgänge.
void ausgaengeEinrichten() {
  for (byte pin = PIN_BLOCK1_VON; pin <= PIN_BLOCK1_BIS; pin++) {
    pinMode(pin, OUTPUT);
  }
  for (byte pin = PIN_BLOCK2_VON; pin <= PIN_BLOCK2_BIS; pin++) {
    pinMode(pin, OUTPUT);
  }
}

// Alle Taster sind Eingänge. Losgelassen lesen wir HIGH, gedrückt LOW.
void tasterEinrichten() {
  pinMode(PIN_TASTER_FUSS_WO, INPUT_PULLUP);
  pinMode(PIN_TASTER_FUSS_NS, INPUT_PULLUP);
  pinMode(PIN_TASTER_NACHT, INPUT_PULLUP);
  pinMode(PIN_TASTER_BUS, INPUT_PULLUP);
  for (byte r = 0; r < 4; r++) {
    pinMode(PIN_TASTER_RTW[r], INPUT_PULLUP);
  }
}

// Läuft einmal beim Start.
void pinsEinrichten() {
  ausgaengeEinrichten();
  tasterEinrichten();
}

// Schaltet eine Autoampel. Bei Rot-Gelb leuchten zwei Lampen, crazy.
void kfzAmpelSchreiben(byte richtung) {
  KfzSignal signal = kfz[richtung];

  bool rot   = (signal == KFZ_ROT  || signal == KFZ_ROTGELB);
  bool gelb  = (signal == KFZ_GELB || signal == KFZ_ROTGELB);
  bool gruen = (signal == KFZ_GRUEN);

  digitalWrite(PIN_KFZ_ROT[richtung], rot);
  digitalWrite(PIN_KFZ_GELB[richtung], gelb);
  digitalWrite(PIN_KFZ_GRUEN[richtung], gruen);
}

// Schaltet ein Signal für Bus oder Bahn. Es leuchtet immer nur eine Lampe.
void weissSchreiben(WeissSignal signal, byte pinHalt, byte pinErwarten, byte pinFrei) {
  digitalWrite(pinHalt,     signal == WEISS_HALT);
  digitalWrite(pinErwarten, signal == WEISS_ERWARTEN);
  digitalWrite(pinFrei,     signal == WEISS_FREI);
}

// Geht den ganzen Wunschzettel durch.
void ausgabenSchreiben() {
  for (byte r = 0; r < 4; r++) {
    kfzAmpelSchreiben(r);
    digitalWrite(PIN_PFEIL_LINKS[r],  pfeilLinks[r]);
    digitalWrite(PIN_PFEIL_RECHTS[r], pfeilRechts[r]);
  }

  // Fußgänger
  digitalWrite(PIN_FUSS_NS_ROT,   fussNS == FUSS_ROT);
  digitalWrite(PIN_FUSS_NS_GRUEN, fussNS == FUSS_GRUEN);
  digitalWrite(PIN_FUSS_WO_ROT,   fussWO == FUSS_ROT);
  digitalWrite(PIN_FUSS_WO_GRUEN, fussWO == FUSS_GRUEN);

  // Bus
  weissSchreiben(busSignal, PIN_BUS_HALT, PIN_BUS_ERWARTEN, PIN_BUS_FREI);

  // Bahnübergang und Straßenbahn
  digitalWrite(PIN_BAHN_GELB, bahnLicht == LZ_GELB);
  digitalWrite(PIN_BAHN_ROT,  bahnLicht == LZ_ROT);
  for (byte gleis = 0; gleis < 2; gleis++) {
    weissSchreiben(tramSignal[gleis], PIN_TRAM_HALT[gleis],
                   PIN_TRAM_ERWARTEN[gleis], PIN_TRAM_FREI[gleis]);
  }
}
