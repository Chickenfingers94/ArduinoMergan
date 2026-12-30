// Block 7: Display
// Zeigt den Fußgängern, wie lange es noch dauert.
// Zeile 1 ist für Nord und Süd, Zeile 2 für West und Ost.
// Anforderungen: A2.8 bis A2.11
// Erklärt von: TODO
#pragma once
#include <LiquidCrystal_I2C.h>
#include "config.h"
#include "zustand.h"

LiquidCrystal_I2C lcd(LCD_ADRESSE, 16, 2);

// Läuft einmal beim Start.
void anzeigeStarten() {
  lcd.init();
  lcd.backlight();
}

// Schreibt eine Zeile, zum Beispiel "W/O: Gruen in 6s".
// Bei zweistelligen Zahlen fehlt das s, weil nur 16 Zeichen passen.
void zeileSchreiben(byte zeile, FussSignal signal, int sekunden) {
  lcd.setCursor(0, zeile);
  if (zeile == 0) lcd.print("N/S:");
  else            lcd.print("W/O:");

  if (sekunden >= 0) {  // bei -1 keine Zeit
    if (signal == FUSS_ROT) lcd.print(" Gruen in ");
    else                    lcd.print(" Rot in ");
    lcd.print(sekunden);
    lcd.print("s");
  }
  lcd.print("            ");  // alte Reste wegwischen
}

// Das steht gerade auf dem Display. -2 heißt: noch nichts.
int angezeigtNS = -2;
int angezeigtWO = -2;
FussSignal signalNS = FUSS_AUS;
FussSignal signalWO = FUSS_AUS;

void anzeigeAktualisieren() {
  // Nur neu schreiben, wenn sich etwas ändert. Sonst flackert es.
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
