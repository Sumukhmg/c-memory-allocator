#include "allocator.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <time.h>

#define ALIGN8(x) (((x)+7)&~7)

typedef struct block {
    size_t size;
    int free;
    struct block* next;
    struct block* prev;
} block_t;

#define BLOCK_SIZE sizeof(block_t)

static block_t* heap_head=NULL;

static size_t total_requested=0;
static size_t total_allocated=0;


/* request memory from OS */

block_t* request_space(size_t size)
{
    size_t total=size+BLOCK_SIZE;

    block_t* block=mmap(
        NULL,
        total,
        PROT_READ|PROT_WRITE,
        MAP_PRIVATE|MAP_ANONYMOUS,
        -1,
        0
    );

    if(block==MAP_FAILED)
        return NULL;

    block->size=size;
    block->free=0;
    block->next=NULL;
    block->prev=NULL;

    if(!heap_head)
        heap_head=block;
    else
    {
        block_t* cur=heap_head;

        while(cur->next)
            cur=cur->next;

        cur->next=block;
        block->prev=cur;
    }

    return block;
}



/* find reusable free block */

block_t* find_free(size_t size)
{
    block_t* cur=heap_head;

    while(cur)
    {
        if(cur->free && cur->size>=size)
            return cur;

        cur=cur->next;
    }

    return NULL;
}



/* merge adjacent blocks */

void coalesce(block_t* b)
{
    if(b->next && b->next->free)
    {
        b->size+=BLOCK_SIZE+b->next->size;

        b->next=b->next->next;

        if(b->next)
            b->next->prev=b;
    }

    if(b->prev && b->prev->free)
    {
        b->prev->size+=BLOCK_SIZE+b->size;

        b->prev->next=b->next;

        if(b->next)
            b->next->prev=b->prev;
    }
}



/* malloc */

void* my_malloc(size_t size)
{
    if(size==0)
        return NULL;

    size=ALIGN8(size);

    total_requested+=size;

    block_t* block=find_free(size);

    if(block)
    {
        block->free=0;
    }
    else
    {
        block=request_space(size);

        if(!block)
            return NULL;
    }

    total_allocated+=block->size;

    return (void*)((char*)block+BLOCK_SIZE);
}



/* free */

void my_free(void* ptr)
{
    if(!ptr)
        return;

    block_t* block=(block_t*)((char*)ptr-BLOCK_SIZE);

    block->free=1;

    coalesce(block);
}



/* calloc */

void* my_calloc(size_t n,size_t s)
{
    size_t total=n*s;

    void* p=my_malloc(total);

    if(p)
        memset(p,0,total);

    return p;
}



/* realloc */

void* my_realloc(void* ptr,size_t size)
{
    if(!ptr)
        return my_malloc(size);

    block_t* block=(block_t*)((char*)ptr-BLOCK_SIZE);

    if(block->size>=size)
        return ptr;

    void* newp=my_malloc(size);

    if(!newp)
        return NULL;

    memcpy(newp,ptr,block->size);

    my_free(ptr);

    return newp;
}



/* fragmentation metrics */

void print_fragmentation_metrics()
{
    printf("\n===== FRAGMENTATION =====\n");

    printf("requested: %zu bytes\n",total_requested);
    printf("allocated: %zu bytes\n",total_allocated);

    double frag=0;

    if(total_allocated)
        frag=(double)(total_allocated-total_requested)/total_allocated;

    printf("fragmentation: %.2f%%\n",frag*100);
}



/* benchmark */

void benchmark_allocator()
{
    printf("\n===== BENCHMARK =====\n");

    const int N=30000;

    void* arr[N];

    clock_t start=clock();

    for(int i=0;i<N;i++)
        arr[i]=my_malloc(64);

    for(int i=0;i<N;i++)
        my_free(arr[i]);

    clock_t end=clock();

    double t=(double)(end-start)/CLOCKS_PER_SEC;

    printf("alloc/free %d ops time: %.4f sec\n",N,t);
}
