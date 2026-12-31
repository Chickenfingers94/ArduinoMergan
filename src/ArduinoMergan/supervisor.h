// Block 3: Supervisor
// Der Chef hier. Er fragt die ganze Zeit: Was ist gerade am wichtigsten?
// Bahn vor Rettungswagen vor Nacht (E4). Ist davon nichts los, gilt der Fahrplan (E8).
// Lampen schaltet er nicht selbst, er ist ja der Chef.
// Er rechnet auch aus, wie lange die Fußgänger noch warten.
// Anforderungen: A2.9 bis A2.11, A5.3, A6.1, A6.2, B2.7
#pragma once
#include "zustand.h"
#include "kfz.h"
#include "fahrplan.h"
#include "nacht_rtw.h"
#include "bahn.h"
#include "pfeile.h"

// Fängt etwas Neues an und startet die Stoppuhr neu.
void modusWechseln(Modus neuerModus) {
  if (neuerModus == modus) return;  // läuft schon, chillen

  // Fußgänger mittendrin abgewürgt? Sorry, dann später nochmal.
  if (fussWO == FUSS_GRUEN) anforderungWO = true;
  if (fussNS == FUSS_GRUEN) anforderungNS = true;
  // Bus abgewürgt? Kommt auch später nochmal dran (E17).
  if (busSignal == WEISS_FREI && neuerModus != MODUS_PFEILE_WO) {
    busAngemeldet = true;
  }
  modus = neuerModus;
  schrittStart = uhrzeit;
  busVorlauf = false;
  phaseLohntSich = genugZeit();
}

// Darf dieser Rettungswagen fahren? Nord und Süd müssen über die Gleise,
// also warten sie, bis die Bahn ganz weg ist. Ost und West nur, bis Süd geräumt hat (E13).
// Nachts wird nicht geräumt, da können Ost und West direkt los.
bool rtwDarfFahren(byte r) {
  bool ueberDieGleise = (r == NORD || r == SUED);
  if (nachtAktiv && !ueberDieGleise) return true;
  if (ueberDieGleise && bahnSchritt != 0) return false;
  if (suedMussRaeumen()) return false;

  // Wer neu kommt, soll es auch noch vor der Bahn schaffen.
  return rtwRichtung == r || passtVorDieBahn(ZEIT_UMSCHALTEN + ZEIT_GRUEN_MIN);
}

// Nach 14 s ist er durch (E14). Wartet schon der nächste, ist der dran.
// Lohnt sich die Phase aus dem Fahrplan nicht mehr, behält er sein Grün bis zur nächsten.
bool rtwFertig() {
  if (!zeitUm(schrittStart, ZEIT_UMSCHALTEN + ZEIT_RTW_GRUEN)) return false;
  for (byte r = 0; r < 4; r++) {
    if (rtwGemerkt[r] && rtwDarfFahren(r)) return true;
  }
  return nachtAktiv || genugZeit();
}

// Ist kein Rettungswagen dran, kommt der nächste an die Reihe.
void rtwAuswaehlen() {
  if (rtwRichtung != KEINE_RICHTUNG) {
    if (rtwFertig()) {
      rtwRichtung = KEINE_RICHTUNG;
    } else if (!rtwDarfFahren(rtwRichtung)) {
      // Die Bahn kommt dazwischen. Hatte er noch gar kein Grün, wartet er nochmal.
      rtwGemerkt[rtwRichtung] = (kfz[rtwRichtung] != KFZ_GRUEN);
      rtwRichtung = KEINE_RICHTUNG;
    }
  }
  for (byte r = 0; r < 4; r++) {
    if (rtwRichtung == KEINE_RICHTUNG && rtwGemerkt[r] && rtwDarfFahren(r)) {
      rtwRichtung = (Richtung)r;  // macht aus der Zahl wieder eine Richtung
      rtwGemerkt[r] = false;
      schrittStart = uhrzeit;    // neuer Wagen, neue Stoppuhr
    }
  }
}

// Steht noch ein Rettungswagen in der Schlange?
bool rtwWartet() {
  return rtwGemerkt[NORD] || rtwGemerkt[OST] || rtwGemerkt[SUED] || rtwGemerkt[WEST];
}

// Fürs Display: Wann bekommen die Fußgänger Grün, die in dieser Phase dran sind?
// Der Fahrplan steht fest, also können wir es einfach ausrechnen (E22).
unsigned long zeitBisFussgaenger(Modus ziel) {
  // Die Phase läuft schon und es reicht noch? Dann geht es gleich los.
  if (modus == ziel) {
    unsigned long warten = restZeit(schrittStart, umschaltDauer(busVorlauf) - ZEIT_ROTGELB);
    if (phasenRest() >= warten + ZEIT_FUSS_GRUEN) return warten;
  }
  // Sonst beim nächsten Mal. Die Phase fängt an, wenn die davor zu Ende ist.
  unsigned long uhr = uhrzeit - minutenStart;
  unsigned long start = PLAN_ENDE[ziel - 1];
  if (uhr >= start) start = start + ZEIT_BAHN_TAKT;  // erst in der nächsten Minute

  bool mitBus = (ziel == MODUS_WESTOST && busAngemeldet);
  return start - uhr + umschaltDauer(mitBus) - ZEIT_ROTGELB;
}

// Eine Zeile auf dem Display: Bei Grün zählt sie bis Rot, nach dem Drücken bis Grün.
int countdownBerechnen(FussSignal signal, bool gedrueckt, Modus phase) {
  if (signal == FUSS_GRUEN) return aufSekunden(restZeit(fussStart, ZEIT_FUSS_GRUEN));
  // Wartet ein Rettungswagen, weiß keiner, wann Grün kommt.
  if (gedrueckt && !rtwWartet()) return aufSekunden(zeitBisFussgaenger(phase));
  return -1;
}

// Wer gerade rübergeht oder die Gleise räumt, darf erst fertig werden (E12).
bool nachtDarfAnfangen() {
  if (modus == MODUS_NACHT) return true;  // ist schon Nacht
  return fussNS != FUSS_GRUEN && fussWO != FUSS_GRUEN && !(modus == MODUS_BAHN && suedMussRaeumen());
}

// Von oben nach unten: Wer zuerst passt, gewinnt.
// Die Bahn steht fest im Fahrplan, ein Rettungswagen fragt vorher bei ihr nach.
void modusBestimmen() {
  rtwAuswaehlen();

  if (rtwRichtung != KEINE_RICHTUNG) {
    modusWechseln(MODUS_RTW);
  } else if (nachtAktiv && nachtDarfAnfangen()) {
    modusWechseln(MODUS_NACHT);
  } else {
    modusWechseln(phaseLautPlan());
  }
}

// Startet den passenden Teil von Block 4.
void modusAusfuehren() {
  switch (modus) {
    case MODUS_BAHN:      bahnRaeumungAblauf();  break;
    case MODUS_WESTOST:   westOstAblauf();       break;
    case MODUS_NORDSUED:  nordSuedAblauf();      break;
    case MODUS_PFEILE_WO:
    case MODUS_PFEILE_NS: pfeilPhaseAblauf();    break;
    case MODUS_RTW:       rtwAblauf();           break;
    case MODUS_NACHT:     nachtAblauf();         break;
  }

  // Bei Nacht und Rettungswagen steht keine Zeit auf dem Display (A2.11).
  countdownNS = -1;
  countdownWO = -1;
  if (!nachtAktiv && modus != MODUS_RTW) {
    countdownNS = countdownBerechnen(fussNS, anforderungNS, MODUS_WESTOST);
    countdownWO = countdownBerechnen(fussWO, anforderungWO, MODUS_NORDSUED);
  }
}
