// =============================================================
// bahn.h – Bahnübergang und Straßenbahnsignale (B2)
// Block 2 und 4a im Diagramm (README.md)
// Meilenstein: M9                        Erklärt von: TODO
//
// Was:   Ein eigener Ablauf nach Tabelle 3, der IMMER läuft – auch
//        bei Nacht und RTW (B2.6). Startet alle 60 s, Gleis wechselt.
// Warum: Der Bahnübergang hat die höchste Priorität (E4). Er läuft
//        deshalb unabhängig vom Modus der Kreuzung. Der Supervisor
//        fragt nur ab, ob gerade ein Bahnzyklus läuft (bahnSchritt > 0).
// Anforderungen: B2.1–B2.7
// =============================================================
#pragma once
#include "config.h"
#include "zustand.h"
#include "kfz.h"

// Setzt Lichtzeichen und Straßenbahnsignale passend zu bahnSchritt (Tabelle 3).
void bahnSignaleSetzen() {
  bahnLicht = LZ_AUS;
  if (bahnSchritt == 3) bahnLicht = LZ_GELB;
  if (bahnSchritt >= 4) bahnLicht = LZ_ROT;

  // Beide Gleise zeigen Halt. Nur das Gleis der nächsten Bahn darf fahren.
  tramSignal[0] = WEISS_HALT;
  tramSignal[1] = WEISS_HALT;
  if (bahnSchritt == 5) tramSignal[bahnGleis] = WEISS_FREI;
  if (bahnSchritt == 6) tramSignal[bahnGleis] = WEISS_ERWARTEN;
}

// Startet alle 60 s einen Bahnzyklus und schaltet die Schritte 1–7
// weiter. Läuft in jedem loop(), egal in welchem Modus (B2.6).
void bahnAblauf() {
  if (bahnSchritt == 0) {
    if (zeitUm(bahnZyklusStart, ZEIT_BAHN_TAKT)) {
      bahnZyklusStart = millis();
      bahnSchritt = 1;
      bahnSchrittStart = millis();
    }
  } else if (zeitUm(bahnSchrittStart, ZEIT_BAHN_SCHRITT[bahnSchritt - 1])) {
    // Das Array beginnt bei 0, die Schritte bei 1. Deshalb "- 1".
    bahnSchritt++;
    bahnSchrittStart = millis();
    if (bahnSchritt > 7) {
      bahnSchritt = 0;             // Bahnübergang wieder frei
      bahnGleis = 1 - bahnGleis;   // nächste Bahn kommt aus der anderen Richtung (B2.2)
    }
  }
  bahnSignaleSetzen();
}

// true, solange keine Fahrzeuge in den Südarm fahren dürfen (Schritte 2–7, B2.5).
// Wird in sicherheit.h geprüft.
bool suedarmGesperrt() {
  return bahnSchritt >= 2;
}

// Kreuzung während des ganzen Bahnzyklus (Schritte 1–7): Nur Süd bekommt Grün,
// damit niemand auf den Gleisen stehen bleibt (B2.4). Das Umschalten
// dauert 4 s, genau wie Schritt 1 in Tabelle 3.
void bahnRaeumungAblauf() {
  fussgaengerRotSetzen();
  umschaltenAuf(false, false, true, false);   // nur Süd
}
