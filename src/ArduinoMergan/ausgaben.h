// =============================================================
// ausgaben.h – Pins einrichten und das Sollbild auf die LEDs schreiben
// Meilenstein: M1                        Erklärt von: TODO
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

// Stellt alle LED- und Buzzer-Pins auf OUTPUT, alle Taster auf INPUT_PULLUP.
void pinsEinrichten() {
  // TODO M1:
  // - Schleife über 4 Richtungen: Kfz-Pins und Pfeil-Pins als OUTPUT
  // - Fußgänger-, Buzzer-, Bus-, Bahn- und Tram-Pins als OUTPUT
  // - alle Taster-Pins als INPUT_PULLUP
}

// Schaltet eine Kfz-Ampel passend zu ihrem Signalbild.
void kfzAmpelSchreiben(byte richtung) {
  // TODO M1: je nach kfz[richtung] die rote, gelbe und grüne LED setzen
  //          (Rot-Gelb = rot UND gelb an; KFZ_AUS = alles aus)
}

// Schreibt das komplette Sollbild auf alle Ausgänge.
void ausgabenSchreiben() {
  // TODO M1: kfzAmpelSchreiben() für alle 4 Richtungen aufrufen
  // TODO M2: Fußgängerampeln
  // TODO M5: Pfeile
  // TODO M8: Busampel
  // TODO M9: Lichtzeichen und Straßenbahnsignale
}
