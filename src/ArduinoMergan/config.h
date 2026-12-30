// =============================================================
// config.h – alle Pins und Zeiten an EINER Stelle
//
// Was:   Pin-Nummern und Zeiten (Tabellen 1–3).
// Warum: Keine Zahlen verstreut im Code. Pin tauschen oder Zeit
//        ändern = genau eine Zeile in dieser Datei.
// =============================================================
#pragma once
#include <Arduino.h>

// ---------------- Kfz-Ampeln ----------------
// Index = Richtung aus typen.h: 0 NORD, 1 OST, 2 SUED, 3 WEST
const byte PIN_KFZ_ROT[4]   = {22, 25, 28, 31};
const byte PIN_KFZ_GELB[4]  = {23, 26, 29, 32};
const byte PIN_KFZ_GRUEN[4] = {24, 27, 30, 33};

// ---------------- Abbiegepfeile ----------------
const byte PIN_PFEIL_LINKS[4]  = {34, 36, 38, 40};
const byte PIN_PFEIL_RECHTS[4] = {35, 37, 39, 41};

// ---------------- Fußgängerampeln (2 Gruppen) ----------------
const byte PIN_FUSS_NS_ROT   = 42;
const byte PIN_FUSS_NS_GRUEN = 43;
const byte PIN_FUSS_WO_ROT   = 44;
const byte PIN_FUSS_WO_GRUEN = 45;

// ---------------- Buzzer (Blindenampel) ----------------
const byte PIN_BUZZER_NS = 46;
const byte PIN_BUZZER_WO = 47;

// ---------------- Busampel (B1) ----------------
const byte PIN_BUS_HALT     = 48;
const byte PIN_BUS_ERWARTEN = 49;
const byte PIN_BUS_FREI     = 50;

// ---------------- Bahnübergang (B2) ----------------
const byte PIN_BAHN_GELB = 51;   // beide Andreaskreuze parallel
const byte PIN_BAHN_ROT  = 52;
// Straßenbahnsignale: [0] = Gleis West, [1] = Gleis Ost
const byte PIN_TRAM_HALT[2]     = {2, 5};
const byte PIN_TRAM_ERWARTEN[2] = {3, 6};
const byte PIN_TRAM_FREI[2]     = {4, 7};

// ---------------- Alle Ausgänge ----------------
// LEDs und Buzzer liegen lückenlos in zwei Blöcken: 2–7 und 22–52.
// Neuer Ausgang außerhalb? Dann hier anpassen.
const byte PIN_BLOCK1_VON = 2;
const byte PIN_BLOCK1_BIS = 7;
const byte PIN_BLOCK2_VON = 22;
const byte PIN_BLOCK2_BIS = 52;

// ---------------- Taster (INPUT_PULLUP: gedrückt = LOW) ----------------
const byte PIN_TASTER_ANFORDERUNG = A0;   // gelb
const byte PIN_TASTER_NACHT       = A1;   // schwarz
const byte PIN_TASTER_RTW[4]      = {A2, A3, A4, A5};   // rot, N O S W
const byte PIN_TASTER_BUS         = A6;   // blau

// ---------------- LCD ----------------
const byte LCD_ADRESSE = 0x27;   // Velxio-Standard

// =============================================================
// Zeiten in Millisekunden
// =============================================================

// Tabelle 1 – Verkehrsampel
const unsigned long ZEIT_SICHERHEITSZONE = 1000;
// Rot (5 s) hat keine eigene Zahl: Es dauert so lange wie das Fußgänger-Grün.
const unsigned long ZEIT_ROTGELB         = 1000;
const unsigned long ZEIT_KFZ_GRUEN_MIN   = 5000;
const unsigned long ZEIT_GELB            = 2000;

// Tabelle 2 – Fußgängerampel
const unsigned long ZEIT_FUSS_GRUEN   = 5000;
// Rot (mind. 7 s) ergibt sich aus dem Ablauf in fussgaenger.h.

// E5: Wartezeit nach Tastendruck bis Gelb
const unsigned long ZEIT_WARTEN_NACH_TASTER = 3000;

// Vom Start des Fußgängerzyklus bis Fußgänger Grün (6 s) und bis zu dessen Ende (11 s)
const unsigned long ZEIT_BIS_FUSS_GRUEN =
  ZEIT_WARTEN_NACH_TASTER + ZEIT_GELB + ZEIT_SICHERHEITSZONE;
const unsigned long ZEIT_BIS_FUSS_ENDE = ZEIT_BIS_FUSS_GRUEN + ZEIT_FUSS_GRUEN;

// Nacht: Blinktakt Gelb (Annahme, nicht vorgegeben)
const unsigned long ZEIT_BLINKEN = 500;

// Umschalten auf eine andere Richtung: Gelb + Sicherheitszone + Rot-Gelb = 4 s
const unsigned long ZEIT_UMSCHALTEN = ZEIT_GELB + ZEIT_SICHERHEITSZONE + ZEIT_ROTGELB;

// Taster nur alle 20 ms abfragen: So stört das Prellen nicht.
const unsigned long ZEIT_ENTPRELLEN = 20;

// RTW: Dauer der Sonderschaltung (Annahme, E14)
const unsigned long ZEIT_RTW_GRUEN = 10000;

// Blindenampel: Takt bei Rot (1 Ton/s), bei Grün (4 Töne/s), Tonlänge
const unsigned long TAKT_AKUSTIK_ROT   = 1000;
const unsigned long TAKT_AKUSTIK_GRUEN = 250;
const unsigned long DAUER_TON          = 50;

// B1 – Busampel
const unsigned long ZEIT_BUS_VORLAUF  = 3000;
const unsigned long ZEIT_BUS_FREI     = 5000;
const unsigned long ZEIT_BUS_ERWARTEN = 2000;

// B2 – Bahnübergang (Tabelle 3, Schritte 1 bis 7)
const unsigned long ZEIT_BAHN_TAKT = 60000;
const unsigned long ZEIT_BAHN_SCHRITT[7] = {4000, 6000, 3000, 2000, 8000, 2000, 2000};
