#ifndef GC_H
#define GC_H

#include <stdbool.h>

#define MAX_REFS 4    // maximale Anzahl ausgehender Referenzen pro Objekt
#define MAX_ROOTS 256 // maximale Anzahl gleichzeitiger Roots (Shadow Stack)

// Ein Objekt im "Heap" unseres Spielzeug-Systems.
// refs[] sind seine ausgehenden Zeiger (Kinder im Objektgraphen).
// next verkettet ALLE jemals erzeugten (noch nicht gesweepten) Objekte,
// damit sweep() linear darueber laufen kann.
typedef struct Object {
    int id;                       // nur zum Debuggen/Ausgeben
    bool marked;                  // true = in der aktuellen Mark-Phase erreicht
    int num_refs;                 // wie viele Slots in refs[] belegt sind
    struct Object* refs[MAX_REFS];
    struct Object* next;
} Object;

// --- Allokation ---
Object* gc_new_object(void);

// --- Referenzen setzen: from bekommt eine Referenz auf to ---
void gc_add_ref(Object* from, Object* to);

// --- Shadow Stack (Roots): das haelt der "Mutator" gerade direkt ---
void gc_push_root(Object* obj);
void gc_pop_root(void);

// --- Der eigentliche Collector ---
void gc_collect(void);

// --- Hilfsfunktionen zum Beobachten, was passiert ---
void gc_print_stats(void);
int gc_live_object_count(void);

#endif