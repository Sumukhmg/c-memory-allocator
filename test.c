#include "allocator.h"
#include <stdio.h>

int main()
{

    printf("===== BASIC TEST =====\n");

    int* a=my_malloc(10*sizeof(int));

    for(int i=0;i<10;i++)
        a[i]=i;

    for(int i=0;i<10;i++)
        printf("%d ",a[i]);

    printf("\n");

    my_free(a);



    printf("\n===== CALLOC TEST =====\n");

    int* b=my_calloc(5,sizeof(int));

    for(int i=0;i<5;i++)
        printf("%d ",b[i]);

    printf("\n");

    my_free(b);



    printf("\n===== REALLOC TEST =====\n");

    int* r=my_malloc(3*sizeof(int));

    r[0]=10;
    r[1]=20;
    r[2]=30;

    r=my_realloc(r,6*sizeof(int));

    r[3]=40;
    r[4]=50;
    r[5]=60;

    for(int i=0;i<6;i++)
        printf("%d ",r[i]);

    printf("\n");

    my_free(r);



    printf("\n===== STRESS TEST =====\n");

    void* arr[20000];

    for(int i=0;i<20000;i++)
        arr[i]=my_malloc(64);

    for(int i=0;i<20000;i++)
        my_free(arr[i]);



    print_fragmentation_metrics();

    benchmark_allocator();

    return 0;
}
