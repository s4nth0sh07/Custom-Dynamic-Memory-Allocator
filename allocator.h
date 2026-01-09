#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include <stddef.h>
#include <pthread.h>

#define ALIGNMENT 8
#define ALIGN(size)       (((size) + (ALIGNMENT-1)) & ~(ALIGNMENT-1))
#define SIZE_T_SIZE       (ALIGN(sizeof(size_t)))

#define GET(p)            (*(size_t *)(p))
#define PUT(p, val)       (*(size_t *)(p) = (val))

#define GET_SIZE(p)       (GET(p) & ~0x7)
#define GET_ALLOC(p)      (GET(p) & 0x1)

#define HDRP(bp)          ((char *)(bp) - SIZE_T_SIZE)
#define FTRP(bp)          ((char *)(bp) + GET_SIZE(HDRP(bp)) - SIZE_T_SIZE)

#define NEXT_BLKP(bp)     ((char *)(bp) + GET_SIZE(HDRP(bp)))
#define PREV_BLKP(bp)     ((char *)(bp) - GET_SIZE(((char *)(bp) - SIZE_T_SIZE*2)))

#define PACK(size, alloc) ((size) | (alloc))

extern void *free_list_head;
extern pthread_mutex_t global_malloc_lock;

void *my_malloc(size_t size);
void my_free(void *ptr);
void *my_realloc(void *ptr, size_t size);
void *my_calloc(size_t num, size_t size);

void list_add(void *bp);
void list_remove(void *bp);
void *coalesce(void *bp);

#endif