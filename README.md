# tricolor-gc

A toy implementation of a **Mark-and-Sweep Garbage Collector** in C,
inspired by the tri-color marking scheme.

## Idea

Objects live on a simple "heap" and form an object graph through their
outgoing references. The collector starts at the *roots* (a shadow stack
held directly by the mutator), marks all reachable objects (**mark**), and
then frees every unmarked object (**sweep**).

## Structure

- [`gc_project/gc.h`](gc_project/gc.h) — public API of the collector
- [`gc_project/gc.c`](gc_project/gc.c) — collector implementation
- [`gc_project/main.c`](gc_project/main.c) — test driver / mutator

### API (Overview)

| Function | Purpose |
|----------|---------|
| `gc_new_object()`   | Allocate a new object |
| `gc_add_ref(from, to)` | Set reference `from → to` |
| `gc_push_root(obj)` / `gc_pop_root()` | Push a root onto / pop it from the shadow stack |
| `gc_collect()`      | Run mark-and-sweep |
| `gc_print_stats()`  | Debug output |
| `gc_live_object_count()` | Number of live objects |

## Build

```sh
gc_project/run.sh
```

This compiles `gc.c` and `main.c`, runs the resulting binary, then cleans
up the build output.

## License

MIT
