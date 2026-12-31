// Alle Pins und Zeiten auf einem Haufen.
// Willst du was ändern? Dann nur hier, der Rest zieht mit.
#pragma once
#include <Arduino.h>

// Ampeln für Autos, immer in der Reihenfolge Nord, Ost, Süd, West
const byte PIN_KFZ_ROT[4]   = {22, 25, 28, 31};
const byte PIN_KFZ_GELB[4]  = {23, 26, 29, 32};
const byte PIN_KFZ_GRUEN[4] = {24, 27, 30, 33};

// Abbiegepfeile
const byte PIN_PFEIL_LINKS[4]  = {34, 36, 38, 40};
const byte PIN_PFEIL_RECHTS[4] = {35, 37, 39, 41};

// Fußgängerampeln: NS sind die Überwege im Norden und Süden, WO im Westen und Osten
const byte PIN_FUSS_NS_ROT   = 42;
const byte PIN_FUSS_NS_GRUEN = 43;
const byte PIN_FUSS_WO_ROT   = 44;
const byte PIN_FUSS_WO_GRUEN = 45;

// Buzzer für blinde Menschen
const byte PIN_BUZZER_NS = 46;
const byte PIN_BUZZER_WO = 47;

// Busampel
const byte PIN_BUS_HALT     = 48;
const byte PIN_BUS_ERWARTEN = 49;
const byte PIN_BUS_FREI     = 50;

// Lichter am Bahnübergang
const byte PIN_BAHN_GELB = 51;
const byte PIN_BAHN_ROT  = 52;
// Signale für die Straßenbahn: erst Gleis West, dann Gleis Ost
const byte PIN_TRAM_HALT[2]     = {2, 5};
const byte PIN_TRAM_ERWARTEN[2] = {3, 6};
const byte PIN_TRAM_FREI[2]     = {4, 7};

// Alle LEDs und Buzzer liegen an den Pins 2 bis 7 und 22 bis 52.
const byte PIN_BLOCK1_VON = 2;
const byte PIN_BLOCK1_BIS = 7;
const byte PIN_BLOCK2_VON = 22;
const byte PIN_BLOCK2_BIS = 52;

// Taster
// Gelb gibt es achtmal, an jeder Fußgängerampel einmal. Vier teilen sich je einen Pin (E15).
const byte PIN_TASTER_FUSS_WO = A0;                // gelb: Überwege West und Ost
const byte PIN_TASTER_FUSS_NS = A7;                // gelb: Überwege Nord und Süd
const byte PIN_TASTER_NACHT   = A1;                // schwarz
const byte PIN_TASTER_RTW[4]  = {A2, A3, A4, A5};  // rot: kommt aus Nord, Ost, Süd, West
const byte PIN_TASTER_BUS     = A6;                // blau

// Adresse des Displays
const byte LCD_ADRESSE = 0x27;

// Ab hier Zeiten. 1000 bedeutet 1 Sekunde.

// Autos (Tabelle 1)
const unsigned long ZEIT_SICHERHEITSZONE = 1000;  // kurz alles Rot
const unsigned long ZEIT_ROTGELB         = 1000;
const unsigned long ZEIT_GELB            = 2000;

// Fußgänger (Tabelle 2)
const unsigned long ZEIT_FUSS_GRUEN   = 5000;

// Eine andere Richtung bekommt Grün: dauert 4 s
const unsigned long ZEIT_UMSCHALTEN = ZEIT_GELB + ZEIT_SICHERHEITSZONE + ZEIT_ROTGELB;

// Der Fahrplan: Jede Minute läuft gleich ab (E8). Hier steht, wann jede Phase zu Ende ist.
const unsigned long PLAN_ENDE[5] = {
  15000,  // Bahn: Süd räumt
  29000,  // West und Ost fahren (10 s Grün)
  37500,  // West und Ost biegen links ab
  51500,  // Nord und Süd fahren (10 s Grün)
  60000   // Nord und Süd biegen links ab
};

// Kürzer lohnt sich Grün nicht. Wer nach einem Rettungswagen so spät dran ist, wartet.
const unsigned long ZEIT_GRUEN_MIN = 3500;

// Blinken bei Nacht
const unsigned long ZEIT_BLINKEN = 500;

// So oft schauen wir nach den Tastern.
const unsigned long ZEIT_ENTPRELLEN = 20;

// So lange hat der Rettungswagen Grün (E14).
const unsigned long ZEIT_RTW_GRUEN = 10000;

// Buzzer: bei Rot langsam, bei Grün schnell
const unsigned long TAKT_AKUSTIK_ROT   = 1000;
const unsigned long TAKT_AKUSTIK_GRUEN = 250;
const unsigned long DAUER_TON          = 50;  // so lang ist ein Ton

// Bus
const unsigned long ZEIT_BUS_VORLAUF  = 3000;  // so viel früher als die Autos
const unsigned long ZEIT_BUS_FREI     = 5000;
const unsigned long ZEIT_BUS_ERWARTEN = 2000;

// Bahn: kommt jede Minute (pünktlich, lol). Darunter die Dauer der Schritte 1 bis 7 (Tabelle 3).
const unsigned long ZEIT_BAHN_TAKT = 60000;
const unsigned long ZEIT_BAHN_SCHRITT[7] = {4000, 6000, 3000, 2000, 8000, 2000, 2000};
// So viele Schritte braucht Süd mindestens zum Räumen. Danach darf ein Rettungswagen los (E13).
const byte BAHN_PFLICHTSCHRITTE = 2;
