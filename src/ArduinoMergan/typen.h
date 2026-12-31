// Eigene Wörter für den Code.
// KFZ_ROT checkt jeder. Bei "1" weiß morgen keiner mehr, was das war.
#pragma once

// Woher kommen die Autos?
enum Richtung { NORD, OST, SUED, WEST, KEINE_RICHTUNG };

// Was zeigt eine Autoampel?
enum KfzSignal { KFZ_AUS, KFZ_ROT, KFZ_ROTGELB, KFZ_GRUEN, KFZ_GELB };

// Was zeigt eine Fußgängerampel?
enum FussSignal { FUSS_AUS, FUSS_ROT, FUSS_GRUEN };

// Was zeigt das Signal für Bus oder Bahn?
enum WeissSignal { WEISS_AUS, WEISS_HALT, WEISS_ERWARTEN, WEISS_FREI };

// Was zeigt das Licht am Bahnübergang?
enum Lichtzeichen { LZ_AUS, LZ_GELB, LZ_ROT };

// Was macht die Kreuzung gerade? (Block 4 im Diagramm)
// Die ersten fünf stehen in der Reihenfolge vom Fahrplan (config.h).
enum Modus { MODUS_BAHN, MODUS_WESTOST, MODUS_PFEILE_WO, MODUS_NORDSUED, MODUS_PFEILE_NS,
             MODUS_RTW, MODUS_NACHT };
