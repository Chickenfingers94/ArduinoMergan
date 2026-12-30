// Block 4d: Fußgängerzyklus
// Wie ein Rezept: Die Tabelle wird Zeile für Zeile abgearbeitet.
// Nord und Süd bleiben dabei die ganze Zeit Rot (E8).
// Anforderungen: A2.2, A2.5, A2.6, A2.9, A2.10, B1.4
// Erklärt von: TODO
#pragma once
#include "config.h"
#include "zustand.h"
#include "kfz.h"

// So sieht eine Zeile im Rezept aus.
struct Schritt {
  unsigned long dauer;  // wie lange?
  KfzSignal westOst;    // Autos aus West und Ost
  FussSignal wo;        // Fußgänger, die über diese Straße gehen
};

// Das Rezept
const Schritt FUSS_ABLAUF[] = {
  { ZEIT_WARTEN_NACH_TASTER,   KFZ_GRUEN,   FUSS_ROT },    // 0: kurz warten
  { ZEIT_GELB,                 KFZ_GELB,    FUSS_ROT },    // 1: Autos bremsen
  { ZEIT_SICHERHEITSZONE,      KFZ_ROT,     FUSS_ROT },    // 2: alle stehen
  { ZEIT_FUSS_GRUEN,           KFZ_ROT,     FUSS_GRUEN },  // 3: Fußgänger gehen
  { ZEIT_ROTGELB,              KFZ_ROTGELB, FUSS_ROT },    // 4: Autos machen sich bereit
  { ZEIT_KFZ_GRUEN_MIN,        KFZ_GRUEN,   FUSS_ROT },    // 5: Autos fahren
};
// Zählt die Zeilen von selbst.
const byte FUSS_ANZAHL_SCHRITTE = sizeof(FUSS_ABLAUF) / sizeof(FUSS_ABLAUF[0]);

// Wie lange dauert es noch bis zu diesem Schritt?
unsigned long restBis(byte ziel) {
  unsigned long summe = 0;
  for (byte i = schritt; i < ziel; i++) {
    summe = summe + FUSS_ABLAUF[i].dauer;
  }
  return restZeit(schrittStart, summe);
}

// Werden wir fertig, bevor die nächste Bahn kommt?
bool passtVorDieBahn(unsigned long dauer) {
  return restZeit(bahnZyklusStart, ZEIT_BAHN_TAKT) > dauer;
}

// Ist gerade kein Bus da?
bool keinBusUnterwegs() {
  return busSignal == WEISS_HALT && !busAngemeldet;
}

// Welche Zeit steht auf dem Display?
void countdownBerechnen() {
  countdownNS = -1;  // Nord und Süd haben immer Grün, also keine Zeit
  if (schritt < 3) {
    countdownWO = aufSekunden(restBis(3));  // so lange noch bis Grün
  } else if (schritt == 3) {
    countdownWO = aufSekunden(restBis(4));  // so lange noch bis Rot
  } else if (anforderungGemerkt && keinBusUnterwegs()
             && passtVorDieBahn(restBis(FUSS_ANZAHL_SCHRITTE) + ZEIT_BIS_FUSS_ENDE)) {
    // nochmal gedrückt: Zeit bis zum nächsten Grün
    countdownWO = aufSekunden(restBis(FUSS_ANZAHL_SCHRITTE) + ZEIT_BIS_FUSS_GRUEN);
  } else {
    countdownWO = -1;  // keiner wartet
  }
}

// Arbeitet das Rezept ab. Sagt true, wenn alles fertig ist.
bool fussgaengerAblauf() {
  // Zeit um? Dann nächste Zeile.
  if (zeitUm(schrittStart, FUSS_ABLAUF[schritt].dauer)) {
    schritt++;
    schrittStart = millis();
  }
  if (schritt >= FUSS_ANZAHL_SCHRITTE) {
    return true;
  }
  // Wartet ein Bus? Dann hören wir hier auf, damit er zuerst fahren kann (E20).
  // Das geht nur ganz am Anfang von Schritt 4, solange West noch Rot zeigt.
  if (schritt == 4 && busAngemeldet && kfz[WEST] == KFZ_ROT) {
    return true;
  }

  // Die aktuelle Zeile auf den Wunschzettel schreiben.
  westOstSetzen(FUSS_ABLAUF[schritt].westOst);
  fussWO = FUSS_ABLAUF[schritt].wo;
  nordSuedSetzen(KFZ_ROT);
  fussNS = FUSS_GRUEN;
  countdownBerechnen();
  return false;
}
