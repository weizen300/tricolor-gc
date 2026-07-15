#ifndef GC_H
#define GC_H

#include <stdbool.h>
#include <stdlib.h>

#define MAX_REFS 4    // maximale Anzahl ausgehender Referenzen pro Objekt
#define MAX_ROOTS 256 // maximale Anzahl gleichzeitiger Roots (Shadow Stack)

// Ein Objekt im "Heap" unseres Spielzeug-Systems.
// refs[] sind seine ausgehenden Zeiger (Kinder im Objektgraphen).
// next verkettet ALLE jemals erzeugten (noch nicht gesweepten) Objekte,
// damit sweep() linear darueber laufen kann.
typedef struct Object {
    struct Object* refs[MAX_REFS];
    struct Object* next;
    uint32_t id;                  // nur zum Debuggen/Ausgeben
    uint16_t num_refs;            // wie viele Slots in refs[] belegt sind
    bool marked;                  // true = in der aktuellen Mark-Phase erreicht
} Object;


// --- Allokation ---
Object* gc_new_object(void);

// --- Referenzen setzen: from bekommt eine Referenz auf to ---
bool gc_add_ref(Object* from, Object* to);

// --- Shadow Stack (Roots): das haelt der "Mutator" gerade direkt ---
bool gc_push_root(Object* obj);
bool gc_pop_root(void);

// --- Der eigentliche Collector ---
void gc_collect(void);

// --- Hilfsfunktionen zum Beobachten, was passiert ---
void gc_print_stats(void);
int gc_live_object_count(void);

#endif