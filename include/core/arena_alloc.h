#pragma once

#include <mimalloc.h>

#include <stdbool.h>
#include <stddef.h> /* size_t */

#define KB 1024
#define MB (KB * KB)

#define _A_DEFAULT_MEM_RESERVE (1ull << 32) // 4GiB

// IF you got this from a function, keep it, please
typedef struct {
        void  *base;
        size_t size;
} _a_m_map;

#ifdef _WIN32
#include <windows.h>
static _a_m_map _a_region_reserve(size_t size)
{
        size += mi_arena_min_alignment();
        void *mem = VirtualAlloc(NULL, size, MEM_RESERVE, PAGE_NOACCESS);
        return (_a_m_map)
        {
                .base = mem, .size = mem == 0 ? 0 : size,
        }
}
static void _a_region_release(_a_m_map m)
{
        if (m.base)
                VirtualFree(m.base, 0, MEM_RELEASE);
}
#else
#include <sys/mman.h>
static _a_m_map _a_region_reserve(size_t size)
{
        size += mi_arena_min_alignment();
        void *p = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
        return (_a_m_map){
            .base = p == MAP_FAILED ? NULL : p,
            .size = p == MAP_FAILED ? 0 : size,
        };
}
static void _a_region_release(_a_m_map m)
{
        munmap(m.base, m.size);
}
#endif

#include <assert.h>
#include <stdint.h>
typedef uint8_t *a_base_ptr;

typedef struct {
        mi_heap_t *heap;
        a_base_ptr base;
        size_t     max_size;
} a_heap_t;

static int a_m_arena_init(_a_m_map m, mi_arena_id_t *arena, size_t size)
{
        if (size < mi_arena_min_size())
                size = mi_arena_min_size();
        if (m.size < size)
                return -1;
        return mi_manage_os_memory_ex(m.base, size, false, false, true, -1, true, arena) == true ? 0 : 1;
}

static int a_new_heap_from_arena(a_heap_t *heap, mi_arena_id_t arena)
{
        if (!heap)
                return -1;
        mi_heap_t *h = mi_heap_new_in_arena(arena);
        if (!h)
                return -1;
        heap->heap = h;
        heap->base = mi_arena_area(arena, &(heap->max_size)); // max_size is not really a precaution, mimalloc uses some more memory to store internal data, might exhaust earlier.
        return 0;
};

static inline uint32_t a_ptr_to_offset(const a_heap_t *h, const void *ptr)
{
        if (!ptr)
                return 0;
        size_t off = (size_t)((const uint8_t *)ptr - (const uint8_t *)h->base);
        assert(off < h->max_size);
        return (uint32_t)off;
}

static inline void *a_offset_to_ptr(const a_heap_t *h, const uint32_t offset)
{
        return offset ? (void *)h->base + offset : NULL;
}
