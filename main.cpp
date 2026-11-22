#include "include/core/arena_alloc.h"
#include "mimalloc.h"
#include <stdlib.h>

int main()
{
        a_memory_map m = a_reserve_mem(A_DEFAULT_MEM_RESERVE);
        int          code = 0;
        // static int a_m_arena_init(_a_m_map m, mi_arena_id_t *arena, size_t size)
        mi_arena_id_t *arena = NULL;
        int            res = a_m_arena_init(m, arena, 4 * GB);
        if (!res)
                return -1;
        a_heap_t heap;
        res = a_new_heap_from_arena(&heap, arena);
        if (!res)
                return -1;
        // TODO: overwrite the default *alloc() libc functions to use mimalloc and our heap.
        //  TODO: Insert main code.
        mi_heap_destroy(heap.heap);

        a_release_mem(m);
        return code;
}
