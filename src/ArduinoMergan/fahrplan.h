// Block 4d: Grün für eine Straße, nach Fahrplan
// Jede Minute läuft gleich ab: Bahn, West-Ost, deren Linksabbieger, Nord-Süd, deren Linksabbieger (E8).
// Die Zeiten stehen in config.h bei PLAN_ENDE. Fußgänger gehen mit, wenn sie gedrückt haben.
// Anforderungen: A2.1, A2.2, A2.4 bis A2.6, B1.4
#pragma once
#include "config.h"
#include "zustand.h"
#include "kfz.h"

// Uhr angucken, im Plan nachschauen: Wer ist gerade dran?
Modus phaseLautPlan() {
  byte phase = 0;
  while (phase < 4 && zeitUm(minutenStart, PLAN_ENDE[phase])) {
    phase++;
  }
  return (Modus)phase;  // macht aus der Zahl wieder einen Namen
}

// Wie lange geht die Phase noch, die laut Plan dran ist?
unsigned long phasenRest() {
  return restZeit(minutenStart, PLAN_ENDE[phaseLautPlan()]);
}

// Reicht die Zeit noch zum Umschalten und für ein bisschen Grün?
bool genugZeit() {
  return phasenRest() > ZEIT_UMSCHALTEN + ZEIT_GRUEN_MIN;
}

// Dürfen die Fußgänger gehen? Frühestens 1 s vor den Autos, dann 5 s lang (E15).
// Wer später drückt, darf auch noch mit, wenn die 5 s reichen.
bool fussgaengerGehen(FussSignal signal, bool gedrueckt) {
  if (signal == FUSS_GRUEN) {
    return !zeitUm(fussStart, ZEIT_FUSS_GRUEN);
  }
  bool autosStehen = zeitUm(schrittStart, umschaltDauer(busVorlauf) - ZEIT_ROTGELB);
  if (gedrueckt && autosStehen && phasenRest() >= ZEIT_FUSS_GRUEN) {
    fussStart = uhrzeit;
    return true;
  }
  return false;
}

// Erst halten alle an, dann bekommt eine Straße Grün. Beide Seiten immer zusammen, sonst
// kommt einem Linksabbieger plötzlich Gegenverkehr entgegen.
bool strasseBekommtGruen() {
  return phaseLohntSich && zeitUm(schrittStart, ZEIT_GELB + ZEIT_SICHERHEITSZONE);
}

// West und Ost fahren, die Fußgänger im Norden und Süden gehen.
void westOstAblauf() {
  // Wartet ein Bus und West ist noch Rot? Dann darf er zuerst.
  if (!zeitUm(schrittStart, ZEIT_GELB + ZEIT_SICHERHEITSZONE)) {
    busVorlauf = busAngemeldet && phasenRest() > ZEIT_BUS_VORLAUF + ZEIT_BUS_FREI;
  }
  bool gruen = strasseBekommtGruen();
  umschaltenAuf(false, gruen, false, gruen);  // Nord, Ost, Süd, West

  fussWO = FUSS_ROT;
  if (fussgaengerGehen(fussNS, anforderungNS)) {
    fussNS = FUSS_GRUEN;
    anforderungNS = false;  // erledigt
  } else {
    fussNS = FUSS_ROT;
  }
}

// Nord und Süd fahren, die Fußgänger im Westen und Osten gehen.
void nordSuedAblauf() {
  bool gruen = strasseBekommtGruen();
  umschaltenAuf(gruen, false, gruen, false);  // Nord, Ost, Süd, West

  fussNS = FUSS_ROT;
  if (fussgaengerGehen(fussWO, anforderungWO)) {
    fussWO = FUSS_GRUEN;
    anforderungWO = false;  // erledigt
  } else {
    fussWO = FUSS_ROT;
  }
}
