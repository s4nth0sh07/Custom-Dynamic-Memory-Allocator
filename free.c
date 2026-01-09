#include "allocator.h"
#include <stdio.h> 

void list_add(void *bp) {
    void **ptr = (void**)bp;
    ptr[0] = NULL;           // Prev
    ptr[1] = free_list_head; // Next
    
    if (free_list_head != NULL) {
        ((void**)free_list_head)[0] = bp;
    }
    free_list_head = bp;
}

void list_remove(void *bp) {
    void **ptr = (void**)bp;
    void *prev = ptr[0];
    void *next = ptr[1];

    if (prev) ((void**)prev)[1] = next;
    else      free_list_head = next;

    if (next) ((void**)next)[0] = prev;
}


void *coalesce(void *bp) {
    size_t prev_alloc = GET_ALLOC(FTRP(PREV_BLKP(bp)));
    size_t next_alloc = GET_ALLOC(HDRP(NEXT_BLKP(bp)));
    size_t size = GET_SIZE(HDRP(bp));

    if (prev_alloc && next_alloc) {              // Case 1: Both Used
        list_add(bp);
        return bp;
    }
    else if (prev_alloc && !next_alloc) {        // Case 2: Next Free
        list_remove(NEXT_BLKP(bp));
        size += GET_SIZE(HDRP(NEXT_BLKP(bp)));
        PUT(HDRP(bp), PACK(size, 0));
        PUT(FTRP(bp), PACK(size, 0));
        list_add(bp);
    }
    else if (!prev_alloc && next_alloc) {        // Case 3: Prev Free
        list_remove(PREV_BLKP(bp));
        size += GET_SIZE(HDRP(PREV_BLKP(bp)));
        PUT(HDRP(PREV_BLKP(bp)), PACK(size, 0));
        PUT(FTRP(bp), PACK(size, 0)); 
        bp = PREV_BLKP(bp);
        list_add(bp);
    }
    else {                                       // Case 4: Both Free
        list_remove(PREV_BLKP(bp));
        list_remove(NEXT_BLKP(bp));
        size += GET_SIZE(HDRP(PREV_BLKP(bp))) + 
                GET_SIZE(HDRP(NEXT_BLKP(bp)));
        PUT(HDRP(PREV_BLKP(bp)), PACK(size, 0));
        PUT(FTRP(NEXT_BLKP(bp)), PACK(size, 0));
        bp = PREV_BLKP(bp);
        list_add(bp);
    }
    return bp;
}

void my_free(void *ptr) {
    if (!ptr) return;

    pthread_mutex_lock(&global_malloc_lock);
    
    size_t size = GET_SIZE(HDRP(ptr));
    PUT(HDRP(ptr), PACK(size, 0));
    PUT(FTRP(ptr), PACK(size, 0));
    
    coalesce(ptr); 
    
    pthread_mutex_unlock(&global_malloc_lock);
}