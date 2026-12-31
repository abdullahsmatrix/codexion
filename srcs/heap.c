# include "codexion.h"

int comes_before(t_request a, t_request b)
{
    if (a.key != b.key)
        return (a.key < b.key);
    if (a.coder_id % 2 != b.coder_id % 2)
        return (a.coder_id % 2 == 1);
    return (a.coder_id < b.coder_id);
}

void heap_push(t_heap *heap, t_request request)
{
    if (heap->size == HEAP_MAX)
        return;
    int i = heap->size;
    heap->array[i] = request;  
    heap->size++;
    while (i > 0 && comes_before(heap->array[i], heap->array[(i - 1) / 2]))
    {
        t_request temp = heap->array[(i-1)/2];
        heap->array[(i-1)/2] = heap->array[i];
        heap->array[i] = temp;
        i = (i - 1) / 2;
    }



}