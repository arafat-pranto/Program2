#include <stdio.h>

void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void insertMinHeap(int heap[], int *size, int data)
{

    (*size)++;
    int index = *size;
    heap[index] = data;

    while (index > 1 && heap[index] < heap[index / 2])
    {
        swap(&heap[index], &heap[index / 2]);
        index = index / 2;
    }
}
int main()
{
    int heap[100];
    int size = 0;

    insertMinHeap(heap, &size, 20);
    insertMinHeap(heap, &size, 25);
    insertMinHeap(heap, &size, 15);
    insertMinHeap(heap, &size,7);

    printf("Min Heap Array : ");

    for(int i = 1; i<=size; i++)
    {
        printf("%d ", heap[i]);

    }
    printf("\n");
    return 0;
}