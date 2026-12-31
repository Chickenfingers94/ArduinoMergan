// Block 4: Umschalten (benutzen alle Teile von Block 4)
// Nie direkt von Grün auf Rot, sonst gibt es Vollbremsungen. Dazwischen kommt Gelb.
// Anforderungen: A2.2, A2.6, A6.2, B1.4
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
unsigned long umschaltDauer(bool mitBus) {
  if (mitBus) {
    return ZEIT_UMSCHALTEN + ZEIT_BUS_VORLAUF - ZEIT_ROTGELB;
  }
  return ZEIT_UMSCHALTEN;
}

// Was zeigt EINE Ampel gerade beim Umschalten?
// Erst 2 s Gelb, dann 1 s Rot, dann 1 s Rot-Gelb, dann Grün (E19).
KfzSignal umschaltBild(KfzSignal jetzt, bool sollGruen, unsigned long zeit) {
  if (sollGruen && jetzt == KFZ_GRUEN) return KFZ_GRUEN;  // hat schon Grün und behält es

  if (zeit < ZEIT_GELB) {
    if (jetzt == KFZ_ROT) return KFZ_ROT;  // wer steht, bleibt halt stehen
    return KFZ_GELB;
  }
  if (!sollGruen) return KFZ_ROT;
  if (zeit < umschaltDauer(busVorlauf) - ZEIT_ROTGELB) return KFZ_ROT;
  if (zeit < umschaltDauer(busVorlauf)) return KFZ_ROTGELB;
  return KFZ_GRUEN;
}

// Schaltet alle vier Ampeln um. true heißt: Diese Richtung bekommt Grün.
void umschaltenAuf(bool nord, bool ost, bool sued, bool west) {
  unsigned long zeit = uhrzeit - schrittStart;
  kfz[NORD] = umschaltBild(kfz[NORD], nord, zeit);
  kfz[OST]  = umschaltBild(kfz[OST],  ost,  zeit);
  kfz[SUED] = umschaltBild(kfz[SUED], sued, zeit);
  kfz[WEST] = umschaltBild(kfz[WEST], west, zeit);
}

// Werden wir fertig, bevor die nächste Bahn kommt?
bool passtVorDieBahn(unsigned long dauer) {
  return restZeit(minutenStart, ZEIT_BAHN_TAKT) > dauer;
}
