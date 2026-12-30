// =============================================================
// anzeige.h – LCD 16x2 mit Countdown für Fußgänger
// Block 7 im Diagramm (README.md)
// Meilenstein: M3                        Erklärt von: TODO
//
// Was:   Zeile 1 = Überwege N/S, Zeile 2 = Überwege W/O.
//        Zeigt "Gruen in Xs" oder "Rot in Xs" oder nichts.
// Warum: Das LCD wird nur neu beschrieben, wenn sich der Text ändert.
//        Ständiges Neuschreiben in jedem loop() würde flackern und
//        das Programm ausbremsen.
// Bibliothek: LiquidCrystal_I2C (in Velxio über "Libraries" installieren)
// Anforderungen: A2.8–A2.11
// =============================================================
#pragma once
#include <LiquidCrystal_I2C.h>
#include "config.h"
#include "zustand.h"

LiquidCrystal_I2C lcd(LCD_ADRESSE, 16, 2);

void anzeigeStarten() {
  lcd.init();
  lcd.backlight();
}

// Schreibt eine Zeile, z. B. "W/O: Gruen in 6s". Bei -1 ohne Zeit.
// Ab 10 s passt das "s" nicht mehr in die 16 Zeichen und fehlt.
void zeileSchreiben(byte zeile, FussSignal signal, int sekunden) {
  lcd.setCursor(0, zeile);
  if (zeile == 0) lcd.print("N/S:");
  else            lcd.print("W/O:");

  if (sekunden >= 0) {
    if (signal == FUSS_ROT) lcd.print(" Gruen in ");
    else                    lcd.print(" Rot in ");
    lcd.print(sekunden);
    lcd.print("s");
  }
  lcd.print("            ");   // Rest der alten Zeile überschreiben
}

// Was steht gerade auf dem LCD? -2 = noch nichts geschrieben
int angezeigtNS = -2;
int angezeigtWO = -2;
FussSignal signalNS = FUSS_AUS;
FussSignal signalWO = FUSS_AUS;

void anzeigeAktualisieren() {
  // Nur neu schreiben, wenn sich etwas geändert hat
  if (countdownNS != angezeigtNS || fussNS != signalNS) {
    zeileSchreiben(0, fussNS, countdownNS);
    angezeigtNS = countdownNS;
    signalNS = fussNS;
  }
  if (countdownWO != angezeigtWO || fussWO != signalWO) {
    zeileSchreiben(1, fussWO, countdownWO);
    angezeigtWO = countdownWO;
    signalWO = fussWO;
  }
}
