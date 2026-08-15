#include <stdio.h>
#include "gc.h"

extern size_t object_count;

int main() {
    Object* root = gc_new_object();
    gc_push_root(root);
    Object* obj2 = gc_new_object();
    gc_add_ref(root, obj2);
    gc_new_object();
    printf("Count before collecting: %zu\n", object_count);
    gc_collect();
    printf("Count after collecting: %zu\n", object_count);
}