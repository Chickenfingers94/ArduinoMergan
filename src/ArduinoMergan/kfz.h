// Block 4e: Grundzustand (und das Umschalten für alle)
// Wenn nichts los ist, haben West und Ost Grün. Nord und Süd haben Pech (E1).
// Nie direkt von Grün auf Rot, sonst gibt es Vollbremsungen. Dazwischen kommt Gelb.
// Anforderungen: A2.1, A2.4, A6.2, B1.4
#pragma once
#include "config.h"
#include "zustand.h"

// West und Ost bekommen dasselbe Bild.
void westOstSetzen(KfzSignal signal) {
  kfz[WEST] = signal;
  kfz[OST]  = signal;
}

// Nord und Süd bekommen dasselbe Bild.
void nordSuedSetzen(KfzSignal signal) {
  kfz[NORD] = signal;
  kfz[SUED] = signal;
}

// Alle Fußgänger warten.
void fussgaengerRotSetzen() {
  fussNS = FUSS_ROT;
  fussWO = FUSS_ROT;
}

// Umschalten dauert 4 s. Wartet ein Bus, dauert es 6 s.
// So kann er 3 s vor den Autos los.
unsigned long umschaltDauer() {
  if (busVorlauf) {
    return ZEIT_UMSCHALTEN + ZEIT_BUS_VORLAUF - ZEIT_ROTGELB;
  }
  return ZEIT_UMSCHALTEN;
}

// Was zeigt EINE Ampel gerade beim Umschalten?
// Erst 2 s Gelb, dann 1 s Rot, dann 1 s Rot-Gelb, dann Grün (E19).
KfzSignal umschaltBild(KfzSignal jetzt, bool sollGruen, unsigned long zeit) {
  if (sollGruen && jetzt == KFZ_GRUEN) return KFZ_GRUEN;  // hat schon Grün und behält es

  if (zeit < ZEIT_GELB) {
    // wer steht, bleibt halt stehen
    if (jetzt == KFZ_ROT || jetzt == KFZ_ROTGELB) return KFZ_ROT;
    return KFZ_GELB;
  }
  if (!sollGruen) return KFZ_ROT;
  if (zeit < umschaltDauer() - ZEIT_ROTGELB) return KFZ_ROT;
  if (zeit < umschaltDauer()) return KFZ_ROTGELB;
  return KFZ_GRUEN;
}

// Schaltet alle vier Ampeln um. true heißt: Diese Richtung bekommt Grün.
void umschaltenAuf(bool nord, bool ost, bool sued, bool west) {
  unsigned long zeit = millis() - schrittStart;
  kfz[NORD] = umschaltBild(kfz[NORD], nord, zeit);
  kfz[OST]  = umschaltBild(kfz[OST],  ost,  zeit);
  kfz[SUED] = umschaltBild(kfz[SUED], sued, zeit);
  kfz[WEST] = umschaltBild(kfz[WEST], west, zeit);
}

// West und Ost bekommen Grün und behalten es.
void grundzustandAblauf() {
  // Wartet ein Bus und West ist noch Rot? Dann darf er zuerst.
  if (!zeitUm(schrittStart, ZEIT_GELB + ZEIT_SICHERHEITSZONE)) {
    busVorlauf = (busAngemeldet && kfz[WEST] != KFZ_GRUEN);
  }

  umschaltenAuf(false, true, false, true);  // Nord, Ost, Süd, West

  fussgaengerRotSetzen();
  // Erst wenn die Autos fahren, dürfen die Fußgänger daneben auch gehen.
  if (kfz[WEST] == KFZ_GRUEN && kfz[OST] == KFZ_GRUEN) {
    fussNS = FUSS_GRUEN;
  }
}
