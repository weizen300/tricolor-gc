# tricolor-gc

Ein Spielzeug-Implementierung eines **Mark-and-Sweep Garbage Collectors** in C,
angelehnt an das Tri-Color-Marking-Verfahren.

## Idee

Objekte leben in einem einfachen "Heap" und bilden über ihre ausgehenden
Referenzen einen Objektgraphen. Der Collector startet bei den *Roots*
(Shadow Stack, den der Mutator direkt hält), markiert alle erreichbaren
Objekte (**mark**) und gibt anschließend alle nicht markierten Objekte
frei (**sweep**).

## Struktur

- [`gc_project/gc.h`](gc_project/gc.h) — öffentliche API des Collectors

### API (Überblick)

| Funktion | Zweck |
|----------|-------|
| `gc_new_object()`   | Neues Objekt allokieren |
| `gc_add_ref(from, to)` | Referenz `from → to` setzen |
| `gc_push_root(obj)` / `gc_pop_root()` | Root auf den Shadow Stack legen / entfernen |
| `gc_collect()`      | Mark-and-Sweep ausführen |
| `gc_print_stats()`  | Debug-Ausgabe |
| `gc_live_object_count()` | Anzahl lebender Objekte |

## Build

```sh
cc -std=c11 -Wall -Wextra gc_project/*.c -o gc
./gc
```

> Die Implementierung (`gc.c`) und ein Testtreiber folgen noch.

## Lizenz

MIT
