// =============================================================
// typen.h – eigene Datentypen
//
// Was:   Namen für Richtungen, Signalbilder und Betriebsmodi.
// Warum: "kfz[WEST] = KFZ_GRUEN" ist lesbarer als "kfz[3] = 3".
//        Ein enum ist intern nur eine Zahl, kostet also nichts.
// =============================================================
#pragma once
#include <Arduino.h>

// Richtungen der Zufahrten. Die Reihenfolge ist auch der Index in
// allen Pin-Arrays aus config.h.
enum Richtung { NORD, OST, SUED, WEST, KEINE_RICHTUNG };

// Signalbild einer Verkehrsampel (Abbildung 3)
enum KfzSignal { KFZ_AUS, KFZ_ROT, KFZ_ROTGELB, KFZ_GRUEN, KFZ_GELB };

// Signalbild einer Fußgängerampel
enum FussSignal { FUSS_AUS, FUSS_ROT, FUSS_GRUEN };

// Weiße Signale für Bus und Straßenbahn (Abbildung 2b)
enum WeissSignal { WEISS_AUS, WEISS_HALT, WEISS_ERWARTEN, WEISS_FREI };

// Lichtzeichen am Andreaskreuz (Abbildung 2c)
enum Lichtzeichen { LZ_AUS, LZ_GELB, LZ_ROT };

// Betriebsmodus der Kreuzung (Block 4 im Diagramm, README.md)
enum Modus { MODUS_GRUND, MODUS_FUSSGAENGER, MODUS_NACHT, MODUS_RTW, MODUS_BAHN };
