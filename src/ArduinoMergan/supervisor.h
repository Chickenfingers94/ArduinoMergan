// =============================================================
// supervisor.h – entscheidet, welcher Modus gerade gilt
// Block 3 im Diagramm (README.md)
// Meilenstein: M2, erweitert in M6, M7, M9   Erklärt von: TODO
//
// Was:   modusBestimmen() wählt den Modus nach Priorität.
//        modusAusfuehren() ruft den Ablauf des aktuellen Modus auf.
// Warum: Die Prioritäten (E4) stehen an genau einer Stelle:
//        Bahnübergang > RTW > Nacht > Fußgänger > Grundzustand.
//        Der Supervisor schaltet selbst KEINE LEDs.
// Anforderungen: A4.3, A5.3, A6.1, A6.2, B2.7
// =============================================================
#pragma once
#include "zustand.h"
#include "kfz.h"
#include "fussgaenger.h"
#include "nacht_rtw.h"
#include "bahn.h"

// Wechselt in einen neuen Modus und startet dessen Ablauf von vorn.
// Ist der Modus schon aktiv, passiert nichts – sonst würde der Ablauf
// in jedem loop() wieder bei Schritt 0 anfangen.
void modusWechseln(Modus neuerModus) {
  if (neuerModus == modus) return;

  // Wird der Zyklus unterbrochen, bevor die Fußgänger fertig sind,
  // merken wir uns die Anforderung wieder (E11).
  if (modus == MODUS_FUSSGAENGER && schritt <= 3) {
    anforderungGemerkt = true;
  }
  // Dasselbe für einen Bus, der gerade "Fahrt frei" hat (E17).
  if (busSignal == WEISS_FREI && neuerModus != MODUS_GRUND) {
    busAngemeldet = true;
  }
  modus = neuerModus;
  schritt = 0;
  schrittStart = millis();
  busVorlauf = false;
}

// Ist gerade kein RTW dran, kommt der nächste gemerkte an die Reihe.
void rtwAuswaehlen() {
  for (byte r = 0; r < 4; r++) {
    if (rtwRichtung == KEINE_RICHTUNG && rtwGemerkt[r]) {
      rtwRichtung = (Richtung)r;   // Zahl 0–3 in den Namen NORD–WEST umwandeln
      rtwGemerkt[r] = false;
    }
  }
}

// Wie viele ms muss eine Anforderung im Grundzustand noch warten?
// Erst wird fertig umgeschaltet, dann gilt die Mindestzeit Grün (Tabelle 1).
unsigned long wartezeitBisZyklus() {
  if (fussNS != FUSS_GRUEN) {   // Umschalten läuft noch
    return restZeit(schrittStart, umschaltDauer() + ZEIT_KFZ_GRUEN_MIN);
  }
  return restZeit(westOstGruenSeit, ZEIT_KFZ_GRUEN_MIN);
}

// Zeigt die Zeit auch dann an, wenn die Anforderung noch wartet (A2.9).
// Steht die Zeit noch nicht fest, bleibt die Zeile leer (A2.11).
void countdownImGrundzustand() {
  if (!anforderungGemerkt) return;
  unsigned long warten = wartezeitBisZyklus();

  // N/S wird direkt nach dem Umschalten Grün, also vor der Mindestzeit.
  if (warten > ZEIT_KFZ_GRUEN_MIN && passtVorDieBahn(warten - ZEIT_KFZ_GRUEN_MIN)) {
    countdownNS = aufSekunden(warten - ZEIT_KFZ_GRUEN_MIN);
  }
  // Ein Bus mit Vorlauf ist vor der Mindestzeit fertig und stört nicht.
  if ((keinBusUnterwegs() || busVorlauf) && passtVorDieBahn(warten + ZEIT_BIS_FUSS_ENDE)) {
    countdownWO = aufSekunden(warten + ZEIT_BIS_FUSS_GRUEN);
  }
}

// Darf der Fußgängerzyklus starten? Nur aus dem Grundzustand, wenn der Bus
// fertig ist (B1.5) und die Zeit vor der nächsten Bahn reicht (E11).
bool fussgaengerDarfStarten() {
  return anforderungGemerkt
      && modus == MODUS_GRUND
      && wartezeitBisZyklus() == 0
      && busSignal == WEISS_HALT
      && passtVorDieBahn(ZEIT_BIS_FUSS_ENDE);
}

// Wählt den Modus. Reihenfolge = Priorität (E4): Die erste Regel, die zutrifft, gewinnt.
void modusBestimmen() {
  if (kfz[WEST] != KFZ_GRUEN || kfz[OST] != KFZ_GRUEN) {
    westOstGruenSeit = millis();   // noch nicht Grün: Zeit beginnt neu
  }
  rtwAuswaehlen();
  bool rtwWartet = (rtwRichtung != KEINE_RICHTUNG);

  // Bei Nacht blinkt die Kreuzung weiter (E12), außer ein RTW wartet (E13).
  if (bahnSchritt > 0 && (!nachtAktiv || rtwWartet)) {
    modusWechseln(MODUS_BAHN);
  } else if (rtwWartet) {
    modusWechseln(MODUS_RTW);
  } else if (nachtAktiv) {
    modusWechseln(MODUS_NACHT);
  } else if (fussgaengerDarfStarten()) {
    anforderungGemerkt = false;
    modusWechseln(MODUS_FUSSGAENGER);
  } else if (modus != MODUS_FUSSGAENGER) {   // ein laufender Zyklus läuft zu Ende
    modusWechseln(MODUS_GRUND);
  }
}

// Führt den Ablauf des aktuellen Modus aus. Meldet ein Ablauf
// "fertig", geht es zurück in den Grundzustand.
void modusAusfuehren() {
  countdownNS = -1;   // ohne Anforderung, bei Nacht und RTW: keine Zeit (A2.11)
  countdownWO = -1;

  switch (modus) {
    case MODUS_GRUND:
      grundzustandAblauf();
      countdownImGrundzustand();
      break;
    case MODUS_FUSSGAENGER:
      if (fussgaengerAblauf()) {
        modusWechseln(MODUS_GRUND);
        countdownImGrundzustand();   // sonst wäre das LCD einen Moment leer
      }
      break;
    case MODUS_NACHT:
      nachtAblauf();
      break;
    case MODUS_RTW:
      if (rtwAblauf()) {
        modusWechseln(MODUS_GRUND);
        modusBestimmen();   // gleich prüfen, ob noch ein RTW oder die Nacht wartet
      }
      break;
    case MODUS_BAHN:
      bahnRaeumungAblauf();   // endet im Supervisor, sobald bahnSchritt wieder 0 ist
      break;
  }
}
