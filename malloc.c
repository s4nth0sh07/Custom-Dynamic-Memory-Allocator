#include "allocator.h"
#include <sys/mman.h>
#include <stdio.h> 

static void *extend_heap(size_t words) {
    size_t size = (words % 2) ? (words + 1) * SIZE_T_SIZE : words * SIZE_T_SIZE;
    void *bp = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    
    if (bp == MAP_FAILED) return NULL;

    PUT(HDRP(bp), PACK(size, 0));
    PUT(FTRP(bp), PACK(size, 0));
    
    return coalesce(bp);
}

void *my_malloc(size_t size) {
    if (size == 0) return NULL;
    size_t asize = ALIGN(size + 2 * SIZE_T_SIZE); 

    pthread_mutex_lock(&global_malloc_lock);

    void *bp = free_list_head;
    while (bp != NULL) {
        size_t curr_size = GET_SIZE(HDRP(bp));
        if (curr_size >= asize) {
            list_remove(bp);
            PUT(HDRP(bp), PACK(curr_size, 1));
            PUT(FTRP(bp), PACK(curr_size, 1));
            pthread_mutex_unlock(&global_malloc_lock);
            return bp;
        }
        bp = ((void**)bp)[1]; 
    }

    bp = extend_heap(asize / SIZE_T_SIZE + 100); 
    if (!bp) {
        pthread_mutex_unlock(&global_malloc_lock);
        return NULL;
    }
    
    size_t block_size = GET_SIZE(HDRP(bp));
    list_remove(bp);
    PUT(HDRP(bp), PACK(block_size, 1));
    PUT(FTRP(bp), PACK(block_size, 1));
    
    pthread_mutex_unlock(&global_malloc_lock);
    return bp;
}