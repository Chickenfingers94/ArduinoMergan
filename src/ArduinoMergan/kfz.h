// =============================================================
// kfz.h – Verkehrsampeln umschalten und Grundzustand
// Block 4e im Diagramm (README.md)
// Meilenstein: M2, M7                    Erklärt von: TODO
//
// Was:   umschaltenAuf() bringt die Kreuzung sicher von jedem Zustand
//        zu der Richtung, die Grün bekommen soll.
//        grundzustandAblauf() schaltet auf West-Ost und bleibt dort.
// Warum: Keine Ampel darf von Grün direkt auf Rot springen. RTW,
//        Bahnübergang und Grundzustand brauchen denselben Übergang,
//        deshalb steht er nur einmal hier.
// Anforderungen: A2.1, A2.4, A6.2, B1.4, Abbildung 3
// Entscheidung: E1 – West-Ost Grün, Nord-Süd Rot, Überwege N/S Grün
// =============================================================
#pragma once
#include "config.h"
#include "zustand.h"

// Setzt die Ampeln West und Ost auf dasselbe Signalbild.
void westOstSetzen(KfzSignal signal) {
  kfz[WEST] = signal;
  kfz[OST]  = signal;
}

// Setzt die Ampeln Nord und Süd auf dasselbe Signalbild.
void nordSuedSetzen(KfzSignal signal) {
  kfz[NORD] = signal;
  kfz[SUED] = signal;
}

// Beide Fußgängergruppen auf Rot.
void fussgaengerRotSetzen() {
  fussNS = FUSS_ROT;
  fussWO = FUSS_ROT;
}

// So lange dauert das Umschalten: normal 4 s. Wartet ein Bus, bleibt West
// 2 s länger Rot, damit der Bus 3 s vor den Autos fährt (B1.4).
unsigned long umschaltDauer() {
  if (busVorlauf) {
    return ZEIT_UMSCHALTEN + ZEIT_BUS_VORLAUF - ZEIT_ROTGELB;
  }
  return ZEIT_UMSCHALTEN;
}

// Signalbild EINER Ampel, "zeit" ms nach Beginn des Umschaltens.
// Ablauf: 2 s Gelb, 1 s alles Rot, 1 s Rot-Gelb, dann Grün.
KfzSignal umschaltBild(KfzSignal jetzt, bool sollGruen, unsigned long zeit) {
  if (sollGruen && jetzt == KFZ_GRUEN) return KFZ_GRUEN;   // bleibt einfach Grün

  if (zeit < ZEIT_GELB) {
    // Wer noch nicht fahren durfte, geht gleich auf Rot. Alle anderen: Gelb.
    if (jetzt == KFZ_ROT || jetzt == KFZ_ROTGELB) return KFZ_ROT;
    return KFZ_GELB;
  }
  if (!sollGruen) return KFZ_ROT;
  if (zeit < umschaltDauer() - ZEIT_ROTGELB) return KFZ_ROT;
  if (zeit < umschaltDauer()) return KFZ_ROTGELB;
  return KFZ_GRUEN;
}

// Schaltet auf die Richtungen um, die mit true angegeben sind.
// Wird in jedem loop() aufgerufen. Die Zeit zählt ab dem Moduswechsel
// (schrittStart). So wird Gelb nie zu kurz, höchstens etwas länger.
void umschaltenAuf(bool nord, bool ost, bool sued, bool west) {
  unsigned long zeit = millis() - schrittStart;
  kfz[NORD] = umschaltBild(kfz[NORD], nord, zeit);
  kfz[OST]  = umschaltBild(kfz[OST],  ost,  zeit);
  kfz[SUED] = umschaltBild(kfz[SUED], sued, zeit);
  kfz[WEST] = umschaltBild(kfz[WEST], west, zeit);
}

// Grundzustand (E1). Kommt die Kreuzung aus einem anderen Modus,
// schaltet sie erst sauber um. Danach ändert sich nichts mehr.
void grundzustandAblauf() {
  // Wartet ein Bus vor der roten Westampel? Dann bekommt er Vorlauf (B1.4).
  // Entschieden wird das nur, solange die Sicherheitszone noch läuft.
  if (!zeitUm(schrittStart, ZEIT_GELB + ZEIT_SICHERHEITSZONE)) {
    busVorlauf = (busAngemeldet && kfz[WEST] != KFZ_GRUEN);
  }

  umschaltenAuf(false, true, false, true);   // Ost und West

  fussgaengerRotSetzen();
  if (kfz[WEST] == KFZ_GRUEN && kfz[OST] == KFZ_GRUEN) {
    fussNS = FUSS_GRUEN;
  }
}
