#include <stdio.h>
#include <stdlib.h>
#include<stdint.h>
#include "allocator/allocator.h"


bool arena_initialize(Arena * arena, size_t capacity){
    if(arena == nullptr){
        fprintf(stderr, "Error: attempt to initialize null Arena.\n");
        return false;
    }
    if(arena->start != nullptr || arena->offset != 0 || arena->capacity != 0){
        fprintf(stderr, "Error: attempt to initialize existing arena.\n");
        return false;
    }
    if(capacity == 0){
        fprintf(stderr, "Error: attempt to initialize arena with size 0.\n");
        return false;
    }
    arena->start = malloc(capacity);
    if(arena->start != nullptr){
        arena->capacity = capacity;
        arena->offset = 0;
        return true;
    }
    fprintf(stderr, "Error: malloc failed in arena initialization.\n");
    return false;
}
void *arena_allocate(Arena * arena, size_t size_needed){
    if(size_needed == 0){ return nullptr; }

    if(arena == nullptr || arena->start == nullptr){
        fprintf(stderr, "Error: attempt to allocate to null Arena.\n");
        return nullptr;
    }
    if(arena->offset > arena->capacity){
        fprintf(stderr, "Error: Overflow. Offset greater than capacity.\n");
        return nullptr;
    }
    size_t alignment = alignof(max_align_t);
    size_t size_taken = (size_needed/alignment) * alignment;

    if (size_needed % alignment != 0){
        if(size_taken > SIZE_MAX - alignment){
            fprintf(stderr, "Error: integer overflow when attempting to allocate to arena.\n");
            return nullptr;
        }
        size_taken+= alignment;
    }

    if(size_taken > arena->capacity - arena->offset){
        fprintf(stderr, "Error: not enough free space in arena.\n");
        return nullptr;
    }

    void * return_value = arena->start + arena->offset;
    arena->offset+=size_taken;

    return return_value;
}
void arena_rollback(Arena * arena, size_t checkpoint){

    if(arena == nullptr || arena->start == nullptr){
        fprintf(stderr, "Error: attempt to rollback null Arena.\n");
        return;
    }
    if(arena->offset > arena->capacity){
        fprintf(stderr, "Error: Overflow. Offset greater than capacity.\n");
        return;
    }
    if(checkpoint % alignof(max_align_t) != 0){
        fprintf(stderr, "Error: invalid memory size for arena rollback.\n");
        return;
    }
    if(checkpoint > arena->offset){
        fprintf(stderr, "Error: invalid size for arena rollback.  Larger than offset.\n");
        return;
    }
    arena->offset = checkpoint;
}
void arena_reset(Arena * arena){
    arena_rollback(arena, 0);
}
void arena_destroy(Arena * arena){
    if(arena == nullptr){ return; }

    free(arena->start);
    arena->start = nullptr;

    arena->offset = 0;
    arena->capacity = 0;
}
