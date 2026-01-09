#include "allocator.h"
#include <string.h> 

void *my_calloc(size_t num, size_t size) {
    size_t total = num * size;
    void *block = my_malloc(total);
    if (!block) return NULL;
    memset(block, 0, total);
    return block;
}

void *my_realloc(void *ptr, size_t size) {
    if (!ptr) return my_malloc(size);
    if (size == 0) { my_free(ptr); return NULL; }

    size_t old_size = GET_SIZE(HDRP(ptr)) - 2*SIZE_T_SIZE; // Payload size
    if (old_size >= size) return ptr;

    void *new_ptr = my_malloc(size);
    if (new_ptr) {
        memcpy(new_ptr, ptr, old_size);
        my_free(ptr);
    }
    return new_ptr;
}