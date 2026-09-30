# tricolor-gc

![Language: C](https://img.shields.io/badge/language-C-blue)
![License: MIT](https://img.shields.io/badge/license-MIT-green)

A minimal **mark-and-sweep garbage collector** written in C, built as a
foundation for **concurrent tri-color marking**.

The goal of this project is to understand garbage collection from the ground
up: how a collector finds live objects, how it reclaims memory, and what it
takes to let collection run alongside the program instead of pausing it.

---

## How it works

Objects live on a simple heap and point to each other through outgoing
references, forming an object graph. The program that creates and links
these objects is called the **mutator**.

The collector works in two phases:

1. **Mark** — Starting from the *roots* (a shadow stack maintained by the
   mutator), the collector follows every reference and marks each object it
   can reach.
2. **Sweep** — It then walks the entire heap and frees every object that was
   not marked.

Because liveness is decided by reachability, not by reference counts,
**cycles are collected too**: two objects that only point to each other are
freed as soon as nothing reachable points to them.

```mermaid
graph LR
    R((Root)) --> A
    A --> B
    B --> C
    D <--> E
    style D stroke-dasharray: 5 5
    style E stroke-dasharray: 5 5
```

*A, B and C are reachable from the root and survive. D and E reference each
other but are unreachable, so they are swept.*

### Why "tri-color"?

Tri-color marking describes the mark phase with three colors:

| Color | Meaning |
|-------|---------|
| ⚪ White | Not yet visited; freed if still white after marking |
| 🔘 Grey  | Reached, but its references have not been scanned yet |
| ⚫ Black | Reached and fully scanned |

The current collector is **stop-the-world**: `gc_collect()` runs to
completion while the mutator waits. The tri-color abstraction is what makes
the next step possible: marking *concurrently* with the mutator, using write
barriers to keep the invariant that a black object never points to a white
one.

---

## API

| Function | Purpose |
|----------|---------|
| `gc_new_object()` | Allocate a new object on the GC heap |
| `gc_add_ref(from, to)` | Add a reference `from → to` |
| `gc_push_root(obj)` / `gc_pop_root()` | Push a root onto / pop it from the shadow stack |
| `gc_collect()` | Run a full mark-and-sweep cycle |
| `gc_live_object_count()` | Number of objects currently alive |
| `gc_print_stats()` | Print debug statistics |

### Example

```c
#include "gc.h"

int main(void) {
    Object *a = gc_new_object();
    gc_push_root(a);                  // a is reachable from the roots

    Object *b = gc_new_object();
    gc_add_ref(a, b);                 // a → b
    gc_add_ref(b, a);                 // b → a (a cycle)

    gc_collect();                     // a and b survive: a is a root
    gc_print_stats();

    gc_pop_root();                    // nothing is rooted anymore
    gc_collect();                     // the cycle a ⇄ b is reclaimed

    return gc_live_object_count();    // 0
}
```

---

## Project structure

```
gc_project/
├── gc.h      # public API of the collector
├── gc.c      # collector implementation (mark + sweep)
├── main.c    # test driver / mutator
└── run.sh    # build, run and clean up
```

## Build & run

Requires a C compiler and a POSIX shell.

```sh
gc_project/run.sh
```

The script compiles `gc.c` and `main.c`, runs the resulting binary, and
cleans up the build output afterwards.

---

## Roadmap

- [x] Object heap and allocation API
- [x] Shadow-stack root set
- [x] Stop-the-world mark-and-sweep, including cyclic structures
- [ ] Concurrent tri-color marking with write barriers
- [ ] Benchmarks: pause times and throughput vs. the stop-the-world baseline

## Further reading

- E. W. Dijkstra, L. Lamport, A. J. Martin, C. S. Scholten, E. F. M. Steffens —
  *On-the-Fly Garbage Collection: An Exercise in Cooperation* (1978), the
  paper that introduced tri-color marking.
- R. Jones, A. Hosking, E. Moss — *The Garbage Collection Handbook*.

## License

MIT