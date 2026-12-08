#ifndef COMPILER_ALLOCATOR_H
#define COMPILER_ALLOCATOR_H

#include <stddef.h>
#include <stdbool.h>

typedef struct {
    unsigned char *start;
    size_t offset;
    size_t capacity;
} Arena;

bool arena_initialize(Arena *, size_t);
void *arena_allocate(Arena *, size_t);
void arena_rollback(Arena *, size_t);
void arena_reset(Arena *);
void arena_destroy(Arena *);

#endif
