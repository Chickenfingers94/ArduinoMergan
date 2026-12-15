// =============================================================
// bahn.h – Bahnübergang und Straßenbahnsignale (B2)
// Meilenstein: M9                        Erklärt von: TODO
//
// Was:   Ein eigener Ablauf nach Tabelle 3, der IMMER läuft – auch
//        bei Nacht und RTW (B2.6). Startet alle 60 s, Gleis wechselt.
// Warum: Der Bahnübergang hat die höchste Priorität (E4). Er läuft
//        deshalb unabhängig vom Modus der Kreuzung und der Supervisor
//        fragt nur ab, ob der Südarm gesperrt ist.
// Anforderungen: B2.1–B2.7
// =============================================================
#pragma once
#include "config.h"
#include "zustand.h"
#include "kfz.h"

// Schaltet die Schritte 1–7 aus Tabelle 3 weiter und setzt
// bahnLicht und tramSignal im Sollbild. Läuft in jedem loop().
void bahnAblauf() {
  // TODO M9: alle ZEIT_BAHN_TAKT einen neuen Zyklus starten,
  //          Schritte mit ZEIT_BAHN_SCHRITT[] weiterschalten,
  //          am Ende bahnGleis wechseln.
  //          Erster Zyklus 60 s nach dem Start.
}

// true, solange keine Fahrzeuge in den Südarm fahren dürfen (Schritte 2–7, B2.5)
bool suedarmGesperrt() {
  return bahnSchritt >= 2 && bahnSchritt <= 7;
}

// Kreuzung während Schritt 1 und 2: West-Ost auf Rot, Süd auf Grün.
// Gibt true zurück, wenn der Bahnübergang wieder frei ist.
bool bahnRaeumungAblauf() {
  // TODO M9: Kfz-Ampeln passend zu bahnSchritt setzen (docs/zeitablauf.md)
  return false;
}
