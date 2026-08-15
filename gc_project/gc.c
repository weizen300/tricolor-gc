#include "gc.h"
#include <stdio.h>

// Linked list of all objects
static Object* all_objects = NULL;
size_t object_count = 0;
static size_t root_count = 0;
// For debugging, every Object has an id
static uint32_t id_count = 0;

static Object* root_stack[MAX_ROOTS];

Object* gc_new_object(void) {
    Object* obj = calloc(1, sizeof(Object));
    if (!obj) {
        printf("No space on the heap left.\n");
        exit(EXIT_FAILURE);
    }
    obj->id = id_count++;
    if (all_objects) {
        obj->next = all_objects;
    }
    all_objects = obj;
    object_count++;
    return obj;
}

static void mark(Object* obj);
static void mark_all_roots(void);
static void sweep(void);


bool gc_add_ref(Object* from, Object* to) {
    if (from->num_refs == MAX_REFS) {
        return false;
    }
    
    // to object gets inserted in the first free space of from
    for (size_t i = 0; i < MAX_REFS; i++) {
        if (!from->refs[i]) {
            from->refs[i] = to;
            from->num_refs++;
            return true;
        }
    }

    return false;
}

bool gc_push_root(Object* obj) {
    if (root_count >= MAX_ROOTS) {
        return false;
    }
    root_stack[root_count++] = obj;
    return true;
}

bool gc_pop_root(void) {
    if (root_count == 0) {
        return false;
    }
    root_stack[--root_count];
}


void gc_collect(void) {
    mark_all_roots();
    sweep();
}

static void mark(Object* obj) {
    if (obj == NULL) {
        return;
    }
    obj->marked = true;
    if (obj->num_refs == 0) {
        return;
    }

    for (size_t i = 0; i < MAX_REFS; i++) {
       if (obj->refs[i] && !obj->refs[i]->marked) {
           mark(obj->refs[i]);
       }
    }
}

static void mark_all_roots(void) {
    for (size_t i = 0; i < root_count; i++) {
        mark(root_stack[i]);
    }
}

static void sweep(void) {
    Object* prev = NULL;
    Object* curr = all_objects;
    while (curr) {
        if (curr->marked) {
            curr->marked = false;
            prev = curr;
            curr = curr->next;
            continue;
        }
        Object* next = curr->next;
        free(curr);
        object_count--;
        if (prev) {
            prev->next = next;
        }
        curr = next;
    }
}

