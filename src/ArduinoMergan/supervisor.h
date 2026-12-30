// Block 3: Supervisor
// Der Chef hier. Er fragt die ganze Zeit: Was ist gerade am wichtigsten?
// Bahn vor Rettungswagen vor Nacht vor Fußgängern (E4).
// Lampen schaltet er nicht selbst, er ist ja der Chef.
// Anforderungen: A4.3, A5.3, A6.1, A6.2, B2.7
#pragma once
#include "zustand.h"
#include "kfz.h"
#include "fussgaenger.h"
#include "nacht_rtw.h"
#include "bahn.h"

// Fängt etwas Neues an und startet die Stoppuhr neu.
void modusWechseln(Modus neuerModus) {
  if (neuerModus == modus) return;  // läuft schon, chillen

  // Fußgänger mittendrin abgewürgt? Sorry, dann später nochmal (E11).
  if (modus == MODUS_FUSSGAENGER && schritt <= 3) {
    anforderungGemerkt = true;
  }
  // Bus abgewürgt? Kommt auch später nochmal dran (E17).
  if (busSignal == WEISS_FREI && neuerModus != MODUS_GRUND) {
    busAngemeldet = true;
  }
  modus = neuerModus;
  schritt = 0;
  schrittStart = millis();
  busVorlauf = false;
}

// Ist kein Rettungswagen dran, kommt der nächste an die Reihe.
void rtwAuswaehlen() {
  for (byte r = 0; r < 4; r++) {
    if (rtwRichtung == KEINE_RICHTUNG && rtwGemerkt[r]) {
      rtwRichtung = (Richtung)r;  // macht aus der Zahl wieder eine Richtung
      rtwGemerkt[r] = false;
    }
  }
}

// Wie lange müssen die Fußgänger noch warten, bis ihr Ablauf startet?
// Die Autos sollen vorher mindestens 5 s Grün haben.
unsigned long wartezeitBisZyklus() {
  if (fussNS != FUSS_GRUEN) {  // die Ampeln schalten noch um
    return restZeit(schrittStart, umschaltDauer() + ZEIT_KFZ_GRUEN_MIN);
  }
  return restZeit(westOstGruenSeit, ZEIT_KFZ_GRUEN_MIN);
}

// Zeigt die Wartezeit schon an, bevor der Ablauf startet (A2.9).
// Funkt die Bahn dazwischen, bleibt das Display leer (E22).
void countdownImGrundzustand() {
  if (!anforderungGemerkt) return;
  unsigned long warten = wartezeitBisZyklus();

  // Überwege Nord und Süd: Grün, sobald umgeschaltet ist
  if (warten > ZEIT_KFZ_GRUEN_MIN && passtVorDieBahn(warten - ZEIT_KFZ_GRUEN_MIN)) {
    countdownNS = aufSekunden(warten - ZEIT_KFZ_GRUEN_MIN);
  }
  // Überwege West und Ost: Grün nach dem ganzen Ablauf
  if ((keinBusUnterwegs() || busVorlauf) && passtVorDieBahn(warten + ZEIT_BIS_FUSS_ENDE)) {
    countdownWO = aufSekunden(warten + ZEIT_BIS_FUSS_GRUEN);
  }
}

// Dürfen die Fußgänger jetzt? Nur wenn kein Bus fährt und keine Bahn stört.
bool fussgaengerDarfStarten() {
  return anforderungGemerkt
      && modus == MODUS_GRUND
      && wartezeitBisZyklus() == 0
      && busSignal == WEISS_HALT
      && passtVorDieBahn(ZEIT_BIS_FUSS_ENDE);
}

// Von oben nach unten: Wer zuerst passt, gewinnt.
void modusBestimmen() {
  // Noch nicht Grün? Dann fängt die Zeit wieder bei 0 an.
  if (kfz[WEST] != KFZ_GRUEN || kfz[OST] != KFZ_GRUEN) {
    westOstGruenSeit = millis();
  }
  rtwAuswaehlen();
  bool rtwWartet = (rtwRichtung != KEINE_RICHTUNG);

  // Nachts blinkt es weiter, auch wenn die Bahn kommt (E12).
  // Nur für einen Rettungswagen räumen wir dann die Kreuzung.
  if (bahnSchritt > 0 && (!nachtAktiv || rtwWartet)) {
    modusWechseln(MODUS_BAHN);
  } else if (rtwWartet) {
    modusWechseln(MODUS_RTW);
  } else if (nachtAktiv) {
    modusWechseln(MODUS_NACHT);
  } else if (fussgaengerDarfStarten()) {
    anforderungGemerkt = false;
    modusWechseln(MODUS_FUSSGAENGER);
  } else if (modus != MODUS_FUSSGAENGER) {  // angefangene Fußgänger dürfen fertig gehen
    modusWechseln(MODUS_GRUND);
  }
}

// Startet den passenden Teil von Block 4.
void modusAusfuehren() {
  countdownNS = -1;  // erst mal keine Zeit anzeigen
  countdownWO = -1;

  switch (modus) {
    case MODUS_GRUND:
      grundzustandAblauf();
      countdownImGrundzustand();  // sonst wäre das Display kurz leer
      break;
    case MODUS_FUSSGAENGER:
      if (fussgaengerAblauf()) {
        modusWechseln(MODUS_GRUND);
        countdownImGrundzustand();
      }
      break;
    case MODUS_NACHT:
      nachtAblauf();
      break;
    case MODUS_RTW:
      if (rtwAblauf()) {
        modusWechseln(MODUS_GRUND);
        modusBestimmen();
      }
      break;
    case MODUS_BAHN:
      bahnRaeumungAblauf();
      break;
  }
}
