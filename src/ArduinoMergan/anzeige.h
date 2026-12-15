// =============================================================
// anzeige.h – LCD 16x2 mit Countdown für Fußgänger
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
  // TODO M3: lcd.init(); lcd.backlight();
}

void anzeigeAktualisieren() {
  // TODO M3: Text für jede Zeile aus countdownNS / countdownWO und
  //          fussNS / fussWO bilden, nur bei Änderung neu schreiben
}
