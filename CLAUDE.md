# CLAUDE.md – Hinweise für KI-Assistenten

Schulprojekt (LF7, Klasse ITS25-1): Ampelsteuerung einer Kreuzung auf einem Arduino Mega 2560 im Simulator Velxio. Zwei Personen, Abgabe am 31.12.2026, 20:00 Uhr (Frist in Moodle) als `.vlx`.
Die Lehrkraft erlaubt KI ausdrücklich, aber das Team muss **jede Zeile erklären können**, und die **Eigenleistung muss erkennbar sein**. Das ist wichtiger als schneller oder eleganter Code.

## Wo was steht

- `README.md` – Diagramm mit Blocknummern, Zuordnung Block → Datei → Funktion, Ordnerstruktur
- `docs/anforderungen.md` – Anforderungen mit IDs (A1.1 … B2.7) und Testtabelle
- `docs/entscheidungen.md` – Auslegungen E1–E22 mit Name und Datum
- `src/ArduinoMergan/` – Code; alle Blöcke sind umgesetzt und werden jetzt mit dem Team getestet und angepasst
- `velxio/ArduinoMergan.vlx` – Schaltung und Code; der Code darin muss gleich `src/` sein
- `demo/index.html` – Vorführseite von der KI, gehört nicht zur Abgabe; die Logik darin ist aus `src/` nach JavaScript übersetzt und muss nach Code-Änderungen neu übersetzt werden

**Minimal halten:** keine neuen Doku-Dateien, nichts doppelt beschreiben. Ändert sich ein Block, dann Diagramm, Tabelle und Dateikopf zusammen ändern.

## So arbeitest du in diesem Repo

1. **Nicht vorgreifen.** Arbeite nur an dem Block, um den es geht. Testergebnisse immer mit Datum und Name eintragen; was die KI getestet hat, heißt auch so.
2. **Das Team schreibt den Code.** Erkläre, gib Hinweise, prüfe und finde Fehler. Schreibe Funktionsinhalte nur, wenn ausdrücklich darum gebeten wird, und dann so, dass jeder Block einzeln erklärbar ist.
3. **Konfliktmatrix** (`docs/konfliktmatrix.md`): Der Entwurf ist von der KI (Lennart, 30.12.). Das Team prüft ihn.
4. **Nichts selbst entscheiden.** Bei offenen Punkten Optionen nennen und eine empfehlen. Das Team entscheidet. Danach in `docs/entscheidungen.md` eintragen. Neue offene Punkte nicht stillschweigend annehmen.
5. **Deutsch und einfach.** Kommentare, Doku und Antworten auf Deutsch, in kurzen Sätzen.

## Regeln für den Code

- kein `delay()`, keine blockierenden Schleifen; Zeiten nur mit `zeitUm()` aus `zustand.h`
- keine Klassen, keine Zeiger, keine `String`-Objekte, kein Event-Queue
- deutsche, sprechende Namen; Funktionen höchstens etwa 30 Zeilen
- **alle Pins und Zeiten nur in `config.h`**
- Module tauschen Daten nur über `zustand.h` aus und schreiben ins **Sollbild**; LEDs schaltet nur `ausgaben.h`, nach der Prüfung in `sicherheit.h`
- ein Modul darf nur Funktionen aus vorher eingebundenen `.h`-Dateien aufrufen (Reihenfolge in `ArduinoMergan.ino`)
- Kommentare kurz, einfach und locker, ab und zu darf ein „lol“ rein, keine Trennlinien aus `=` oder `-`
- jede Block-Datei beginnt mit: Block, ein bis drei Sätze, Anforderungen; Entscheidungs-IDs nur, wo sie helfen (`E5`)

## Prüfen und committen

Beim Prüfen gilt: „Nicht verboten“ heißt nicht „richtig“. Die Aufgabe ist absichtlich so geschrieben, dass wörtliches Lesen in die Irre führt.

1. Erst ohne Blick auf die Lösung aufschreiben, was man an einer echten Kreuzung sehen müsste. Dann vergleichen.
2. Prüfer bekommen nicht unsere Begründungen (`docs/entscheidungen.md`), sonst übernehmen sie die nur.
3. Fragen: Geht jede Lampe mal an? Bewirkt jeder Taster etwas? Wartet jemand ohne Grund?
4. Jede Abweichung ist ein Fehler, bis das Team sie freigibt. Die KI winkt nichts selbst durch, auch nicht als „bewusst so“.


- Kompilieren: Die GitHub Action `.github/workflows/kompilieren.yml` prüft jeden Push (`arduino:avr:mega` mit der Bibliothek *LiquidCrystal I2C*). Lokal gibt es keinen Compiler, nur `arduino-cli` im Docker-Container `velxio`.
- Verhalten in Velxio testen und das Ergebnis mit Datum und Name in `docs/anforderungen.md` eintragen. Erst dann abhaken.
- Commit-Nachrichten: `Block 4d: Fahren (A2.1)`. Commit und Push nur, wenn das Team es will.
