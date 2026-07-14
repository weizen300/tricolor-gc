# Projekt: Tri-Color Garbage Collector in C (Lernprojekt)

## Ziel

Ich lerne, wie Garbage Collection intern funktioniert, indem ich selbst einen
Collector in C schreibe. Ich bin kein C-Profi. Endziel ist ein **inkrementeller
Tri-Color-Mark-and-Sweep-Collector mit Write Barrier**. Vorher baue ich einen
einfachen **Mark-and-Sweep-Collector**, aus zwei Gründen: zum Üben, und weil er
später als **Vergleichs-Orakel** dient, um den Tri-Color-Collector auf
Korrektheit zu testen.

## Wichtigste Regel für Claude, wenn du hier hilfst

**Ich will den Code selbst schreiben.** Wenn ich nach Hilfe frage:

- Gib mir zuerst Hinweise, Fragen oder Denkanstöße, keinen fertigen Code.
- Erklär mir, *warum* ein Ansatz funktioniert oder nicht, statt es einfach zu
  reparieren.
- Schreib mir nur dann vollständigen Code, wenn ich explizit "schreib das für
  mich" oder Ähnliches sage.
- Code-Reviews sind super: sag mir, was an meinem Code falsch/unsauber ist und
  warum, aber lass mich die Korrektur selbst tippen.

## Fahrplan

### Phase 1 — Mark-and-Sweep (aktuell)

- Einfacher, rekursiver Stop-the-world-Collector.
- Dient als **Oracle** für Phase 2: nach jedem simulierten Tri-Color-Lauf
  einmal stumpf mit dieser Variante gegenprüfen, ob dieselben Objekte als
  erreichbar gelten.

### Phase 2 — Tri-Color Incremental GC

- Collector läuft "häppchenweise" (ein `gc_step()` pro Aufruf), simuliert
  Nebenläufigkeit **ohne echte Threads** — ich rufe `gc_step()` und
  Mutator-Operationen selbst abwechselnd auf.
- Barriere: **Insertion Barrier (Dijkstra/Steele)**, bewusst entschieden
  gegen SATB/Deletion Barrier für die erste Version (beide zu mischen wäre
  gefährlich, siehe unten).

## Bereits getroffene Designentscheidungen

- **Sprache:** C, kein Assembly nötig.
- **Keine echten Threads.** Alles single-threaded, Nebenläufigkeit wird durch
  manuelles Interleaving von Mutator-Code und `gc_step()`-Aufrufen simuliert.
  Deshalb: keine Atomics/Memory-Fences nötig, keine Lock-Freiheit — das wäre
  nur für echte Multi-Thread-Concurrency relevant.
- **Roots:** Shadow Stack (eigenes Array, push/pop), kein Scannen des echten
  C-Stacks, kein `setjmp`, kein Assembly.
- **Objektmodell:** `gc.h` existiert bereits (siehe Datei im Projektordner).
  Feste Anzahl Referenzen pro Objekt (`MAX_REFS`), intrusive Linked List aller
  Objekte für Sweep, `id`-Feld fürs Debuggen.
- **Sweep läuft eingefroren** (kurze Pause), nicht nebenläufig — der
  Zeitgewinn durch nebenläufiges Sweepen ist klein, der Zusatzaufwand
  (Allocate-Black überall im Allocator, thread-sichere Freiliste) lohnt sich
  für dieses Lernprojekt nicht. Die eigentliche Herausforderung soll die
  Markierung sein, nicht Sweep-Infrastruktur.
- **Neue Objekte während eines laufenden Zyklus:** Falls das später relevant
  wird — Konvention ist "Allocate Black" (neue Objekte werden nicht weiss
  geboren, damit sie nie versehentlich gesweept werden).

## Kritischer Punkt: Mark-zu-Sweep-Übergang

Sweep darf erst starten, wenn die graue Menge **nachweislich leer bleibt**,
nicht nur "gerade leer aussieht". Vor dem eigentlichen Sweep-Aufruf darf keine
Mutator-Operation mehr zwischen "graue Menge fertig geleert" und "Sweep läuft"
eingeschoben werden — sonst kann ein frisch grau gefärbtes Objekt mit noch
weissen Kindern verloren gehen, während der Sweep schon läuft. In der Praxis:
eine Funktion, die Drain-Phase und Sweep als einen atomaren Block behandelt,
ohne Mutator-Aufrufe dazwischen.

## Die Tri-Color-Invariante (Kernidee, für Referenz)

**Stark:** Kein schwarzes Objekt zeigt direkt auf ein weisses Objekt — muss
zu jedem Zeitpunkt der Markierungsphase gelten. Die Insertion Barrier
erzwingt das: Bei jeder Zuweisung `a.feld = b` wird `b` sofort grau gefärbt,
falls es weiss war, *bevor* die Zuweisung sichtbar wird.

**Sicherheits-Argument:** Wenn diese Invariante durchgehend gilt, ist am Ende
der Markierung (graue Menge leer, korrekt synchronisiert) kein erreichbares
Objekt mehr weiss. Farbe ist am Ende nur noch ein Cache für dieses
Beweisergebnis — Sweep prüft nur noch die Farbe, keine Erreichbarkeit erneut.

**Klassischer Gegenbeweis-Testfall** (unbedingt als Test einbauen): Ein
schwarzes Objekt bekommt eine neue Referenz auf ein weisses Kind, während im
selben Moment der letzte andere Pfad zu diesem Kind gelöscht wird. Ohne
Barriere geht das Kind verloren (Use-after-free). Mit korrekter Barriere
bleibt es sicher grau.

## Teststrategie

- **Monotonie-Assertion:** Farbe eines Objekts darf nie rückwärts wechseln
  (schwarz→grau, grau→weiss, schwarz→weiss sind alle Bugs). Als Assertion
  einbauen, nicht nur hoffen.
- **Sicherheits-Orakel:** Nach jedem simulierten Tri-Color-Lauf zusätzlich
  einmal das Mark-and-Sweep aus Phase 1 laufen lassen (rein lesend, ohne
  wirklich zu sweepen) und vergleichen: Jedes Objekt, das das Orakel für
  erreichbar hält, darf beim Tri-Color-Collector nicht weiss sein.
- **Fuzzer:** zufällig Objekte anlegen, Zeiger umverdrahten, absichtlich
  Zyklen erzeugen, Roots droppen, zwischendurch `gc_step()` aufrufen.
- Der Gegenbeispiel-Testfall (siehe oben) zuerst, bevor der Fuzzer losläuft —
  das ist der Fall, an dem eine kaputte Barriere zuerst zerbricht.

## Konventionen

- Kommentare auf Deutsch.
- Funktionsnamen mit `gc_`-Präfix für öffentliche API, `static` für internes.
- Datei-Layout: `gc.h` (Deklarationen), `gc.c` (Logik), `main.c`
  (Testprogramm/Mutator), `Makefile`.