# CLAUDE.md – Hinweise für KI-Assistenten

Schulprojekt (LF7, Klasse ITS25-1): Ampelsteuerung einer Kreuzung auf einem Arduino Mega 2560 im Simulator Velxio. Zwei Personen, Abgabe am 31.12.2026, 20:00 Uhr (Frist in Moodle) als `.vlx`.
Die Lehrkraft erlaubt KI ausdrücklich, aber das Team muss **jede Zeile erklären können**, und die **Eigenleistung muss erkennbar sein**. Das ist wichtiger als schneller oder eleganter Code.

## Wo was steht

- `README.md` – Diagramm mit Blocknummern, Zuordnung Block → Datei → Funktion, Ordnerstruktur
- `docs/anforderungen.md` – Anforderungen mit IDs (A1.1 … B2.7) und Testtabelle
- `docs/entscheidungen.md` – Auslegungen E1–E21 mit Status (✅ entschieden, 💡 Vorschlag)
- `src/ArduinoMergan/` – Code; M1 bis M9 sind umgesetzt und werden jetzt mit dem Team getestet und angepasst
- `velxio/ArduinoMergan.vlx` – Schaltung und Code; der Code darin muss gleich `src/` sein

**Minimal halten:** keine neuen Doku-Dateien, nichts doppelt beschreiben. Ändert sich ein Block, dann Diagramm, Tabelle und Dateikopf zusammen ändern.

## So arbeitest du in diesem Repo

1. **Nicht vorgreifen.** Arbeite nur am Meilenstein, um den es geht. `Erklärt von: TODO` und leere Testergebnisse füllt nur das Team aus.
2. **Das Team schreibt den Code.** Erkläre, gib Hinweise, prüfe und finde Fehler. Schreibe Funktionsinhalte nur, wenn ausdrücklich darum gebeten wird, und dann so, dass jeder Block einzeln erklärbar ist.
3. **Die Konfliktmatrix nicht ausfüllen** (`docs/konfliktmatrix.md`). Sie ist Eigenleistung; du darfst sie nur prüfen.
4. **Nichts selbst entscheiden.** Bei offenen Punkten Optionen nennen und eine empfehlen. Das Team entscheidet. Danach in `docs/entscheidungen.md` eintragen. Offene Punkte (Status 💡) nicht stillschweigend annehmen.
5. **KI-Nutzung protokollieren.** Nach jeder Sitzung eine Zeile in `docs/ki-protokoll.md` ergänzen.
6. **Deutsch und einfach.** Kommentare, Doku und Antworten auf Deutsch, in kurzen Sätzen.

## Regeln für den Code

- kein `delay()`, keine blockierenden Schleifen; Zeiten nur mit `zeitUm()` aus `zustand.h`
- keine Klassen, keine Zeiger, keine `String`-Objekte, kein Event-Queue
- deutsche, sprechende Namen; Funktionen höchstens etwa 30 Zeilen
- **alle Pins und Zeiten nur in `config.h`**
- Module tauschen Daten nur über `zustand.h` aus und schreiben ins **Sollbild**; LEDs schaltet nur `ausgaben.h`, nach der Prüfung in `sicherheit.h`
- ein Modul darf nur Funktionen aus vorher eingebundenen `.h`-Dateien aufrufen (Reihenfolge in `ArduinoMergan.ino`)
- jede Datei hat den Kommentarkopf (Block, Was, Warum, Anforderungen, Meilenstein, Erklärt von); Kommentare nennen Anforderungs- und Entscheidungs-IDs (`// A2.3, E5`)

## Prüfen und committen

- Kompilieren: Die GitHub Action `.github/workflows/kompilieren.yml` prüft jeden Push (`arduino:avr:mega` mit der Bibliothek *LiquidCrystal I2C*). Lokal gibt es keinen Compiler, nur `arduino-cli` im Docker-Container `velxio`.
- Verhalten testet das Team in Velxio und trägt es in `docs/anforderungen.md` ein. Erst dann wird die Anforderung abgehakt.
- Commit-Nachrichten: `M2: Grundzustand (A2.1)`. Commit und Push nur, wenn das Team es will.
