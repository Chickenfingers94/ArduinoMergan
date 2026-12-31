// Block 7: Display
// Sagt den Fußgängern, wie lange sie noch rumstehen.
// Zeile 1 ist für Nord und Süd, Zeile 2 für West und Ost.
// Anforderungen: A2.8 bis A2.11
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
// Es passen genau 16 Zeichen. Ab 10 s fällt darum bei Gruen ein Leerzeichen weg.
void zeileSchreiben(byte zeile, FussSignal signal, int sekunden) {
  lcd.setCursor(0, zeile);
  if (zeile == 0) lcd.print("N/S:");
  else            lcd.print("W/O:");

  if (sekunden < 0) {
    lcd.print("            ");  // keine Zeit, Rest der Zeile leer
  } else {
    if (signal != FUSS_ROT) lcd.print(" Rot in ");
    else if (sekunden < 10) lcd.print(" Gruen in ");
    else                    lcd.print("Gruen in ");
    lcd.print(sekunden);
    lcd.print("s  ");  // die Leerzeichen putzen alte Reste weg
  }
}

// Das steht gerade auf dem Display. -2 heißt: noch nichts.
int angezeigtNS = -2;
int angezeigtWO = -2;
FussSignal signalNS = FUSS_AUS;
FussSignal signalWO = FUSS_AUS;

void anzeigeAktualisieren() {
  // Nur neu schreiben, wenn sich etwas ändert. Sonst flackert es wie blöd.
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
