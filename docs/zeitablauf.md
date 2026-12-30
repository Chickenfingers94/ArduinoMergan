# Zeitablauf

> Zwei Varianten, umgesetzt ist Variante A (E8). Bitte die Rechnungen nachprüfen. Das Ergebnis wird 1:1 zur Phasentabelle in `fussgaenger.h`.

Alle Zeitstrahlen beginnen bei **t = 0 s = Druck auf den Anforderungstaster** im Grundzustand.

## Was die Vorgaben verraten

- Das LCD-Beispiel `Gruen in 6s` passt genau zu: **3 s Wartezeit + 2 s Gelb + 1 s Sicherheitszone = 6 s** (E5).
- Tabelle 1 nennt für die Verkehrsampel **Sicherheitszone 1 s + Rot 5 s**. Tabelle 2 nennt für die Fußgänger **Grün 5 s**. Die Fußgänger sind also genau so lange grün, wie die Verkehrsampel nach der Sicherheitszone rot ist.
- Tabelle 2 „Rot 7 s“ verstehen wir als Mindest-Rotzeit der Fußgänger, bevor eine neue Anforderung wieder Grün bringt (mindestens Rot-Gelb 1 s + Mindestgrün 5 s des Verkehrs + 1 s). Bei uns sind es mindestens 12 s, weil 3 s Wartezeit und 2 s Gelb dazukommen (1 + 5 + 3 + 2 + 1).

## Variante A: Nur West-Ost wird unterbrochen

Nord-Süd bleibt Rot, die Überwege N/S bleiben Grün (sie kreuzen nur die rote Nord-Süd-Fahrbahn).

```mermaid
gantt
    title Variante A – Fußgängerzyklus
    dateFormat ss
    axisFormat %S s
    section Verkehr W-O
    Grün (Warten 3 s)      :a1, 00, 3s
    Gelb                   :crit, a2, 03, 2s
    Sicherheitszone        :a3, 05, 1s
    Rot                    :crit, a4, 06, 5s
    Rot-Gelb               :a5, 11, 1s
    Grün (Mindestzeit)     :a6, 12, 5s
    section Verkehr N-S
    Rot                    :crit, b1, 00, 17s
    section Fußgänger W/O
    Rot                    :crit, c1, 00, 6s
    Grün                   :c2, 06, 5s
    Rot (mind. 7 s)        :crit, c3, 11, 7s
    section Fußgänger N/S
    Grün                   :d1, 00, 17s
```

| Prüfung | Ergebnis |
|---|---|
| Tabelle 1 (Sz 1, Rot 5, Rot-Gelb 1, Grün 5, Gelb 2) | passt genau |
| Tabelle 2 (Sz 1, Grün 5, Rot 7) | Sz und Grün passen genau, Rot ist mit mindestens 12 s eingehalten |
| LCD `W/O: Gruen in 6s` bei t = 0 | passt |
| Schwäche | Nord-Süd bekommt im Normalbetrieb nie Grün |

## Variante B: Kreuzung wechselt auf Nord-Süd

Beide Richtungen tauschen; Fußgänger laufen jeweils parallel zum grünen Verkehr.

```mermaid
gantt
    title Variante B – Fußgängerzyklus
    dateFormat ss
    axisFormat %S s
    section Verkehr W-O
    Grün (Warten 3 s)      :a1, 00, 3s
    Gelb                   :crit, a2, 03, 2s
    Rot                    :crit, a3, 05, 10s
    Rot-Gelb               :a4, 15, 1s
    Grün                   :a5, 16, 5s
    section Verkehr N-S
    Rot                    :crit, b1, 00, 6s
    Rot-Gelb               :b2, 06, 1s
    Grün                   :b3, 07, 5s
    Gelb                   :crit, b4, 12, 2s
    Rot                    :crit, b5, 14, 7s
    section Fußgänger W/O
    Rot                    :crit, c1, 00, 6s
    Grün                   :c2, 06, 5s
    Rot                    :crit, c3, 11, 10s
    section Fußgänger N/S
    Grün                   :d1, 00, 3s
    Rot                    :crit, d2, 03, 12s
    Grün                   :d3, 15, 6s
```

| Prüfung | Ergebnis |
|---|---|
| Tabelle 1 | Rot von W-O dauert 10 s statt 5 s – passt nicht |
| Tabelle 2 | Grün 5 s passt |
| LCD `W/O: Gruen in 6s` bei t = 0 | passt |
| Stärke | realistischer, beide Richtungen kommen dran |

**Entscheidung:** ☑ Variante A ☐ Variante B → E8 in [entscheidungen.md](entscheidungen.md)

## Fußgängerzyklus mit wartendem Bus (B1.4, E20)

Der Bus meldet sich an, während West-Ost Rot hat. Der Zyklus endet dann nach dem Fußgänger-Grün (t = 11 s), und der Grundzustand schaltet West-Ost mit Bus-Vorlauf wieder ein.

```mermaid
gantt
    title Rückkehr mit Bus-Vorlauf
    dateFormat ss
    axisFormat %S s
    section Verkehr W-O
    Rot                    :crit, a1, 06, 10s
    Rot-Gelb               :a2, 16, 1s
    Grün                   :a3, 17, 7s
    section Busampel
    Halt                   :crit, b1, 06, 8s
    Fahrt frei             :b2, 14, 5s
    Halt zu erwarten       :b3, 19, 2s
    Halt                   :crit, b4, 21, 3s
    section Fußgänger W/O
    Grün                   :c1, 06, 5s
    Rot                    :crit, c2, 11, 13s
```

## Bahnübergang aus dem Grundzustand (B2)

t = 0 s ist hier der Start eines Bahnzyklus (alle 60 s).

```mermaid
gantt
    title Bahnübergang – Tabelle 3
    dateFormat ss
    axisFormat %S s
    section Ablauf
    1 Umschalten           :s1, 00, 4s
    2 Räumen               :s2, 04, 6s
    3 Lichtzeichen Gelb    :s3, 10, 3s
    4 Rot, Bahn Halt       :crit, s4, 13, 2s
    5 Bahn Fahrt frei      :s5, 15, 8s
    6 Halt zu erwarten     :s6, 23, 2s
    7 Räumzeit             :crit, s7, 25, 2s
    section Verkehr W-O
    Gelb                   :w1, 00, 2s
    Rot                    :crit, w2, 02, 25s
    section Verkehr Süd
    Rot                    :crit, su1, 00, 3s
    Rot-Gelb               :su2, 03, 1s
    Grün                   :su3, 04, 23s
    section Verkehr Nord
    Rot                    :crit, n1, 00, 27s
```

Schritt 1 setzt sich aus Tabelle 1 zusammen: **2 s Gelb + 1 s Sicherheitszone + 1 s Rot-Gelb = 4 s**.

**Wichtig:** Während der Schritte 2–7 darf kein Strom in den Südarm fahren. Die West-Hauptampel erlaubt aber auch Rechtsabbieger nach Süden, die Ost-Hauptampel Linksabbieger nach Süden. Deshalb müssen West und Ost bis Schritt 7 Rot bleiben, nicht nur Nord.
