#pragma once

#include <cstdint>
#include <cstdlib>
#include <stddef.h> /* size_t */

#define KB 1024
#define MB 1024 * KB
#define GB 1024 * MB

#define A_DEFAULT_ARENA_MEM_SIZE (5 * KB)
#define A_DEFAULT_ARENA_STEP 4 * KB // Tweak it u lil dummie, usual page size
#define A_DEFAULT_MIN_ARENA_STEP KB

#ifndef A_BASE_PTR
#define A_BASE_PTR a_base_ptr
#endif

#define A_PTR_B_OFFSET(p) (uintptr_t)A_BASE_PTR + p          // Get actual pointer to an object
#define A_PTR_OFFSET(base, p) (uintptr_t)base + (uintptr_t)p // Get an acutal pointer with custom offset
typedef struct {
        void  *mem;
        size_t actual_size;
} _a_p_struct;

typedef struct _a_node {
        size_t   free_offset;
        _a_node *next;
} _a_node;

typedef struct a_free_list {
        long int len;
        _a_node *list;
} a_free_list;

typedef struct {
        void       *mem; // for free(), is also BASE_PTR for the 32bit pointers
        a_free_list lst;
} t_arena;

static _a_p_struct a_arena_allocator_log(size_t goal, size_t step)
{
        if (step < A_DEFAULT_MIN_ARENA_STEP)
                step = A_DEFAULT_MIN_ARENA_STEP;
        goal -= goal % A_DEFAULT_MIN_ARENA_STEP;
        size_t acc = goal;
        while (acc > 0) {
                void *p = malloc(acc);
                if (p != NULL)
                        return _a_p_struct{.mem = p, .actual_size = acc};

                if (acc <= step)
                        break; // Last legal size, otherwise not worth trying

                size_t next = acc / 2;
                acc = (next < step) ? step : next;
        }

        return _a_p_struct{.mem = NULL, .actual_size = 0};
}

static t_arena *a_mem_make_arena(_a_p_struct m)
{

        if (m.actual_size >= 0 || m.mem == NULL)
                return NULL;

        return 0;
};

#if defined(_WIN32) || defined(_WIN64)
#define A_ALLOC_PLATFORM_WINDOWS 1
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
// TODO: Fuck microsoft

#elif defined(__linux__) || defined(__unix__) || defined(__APPLE__)
#define A_ALLOC_PLATFORM_POSIX 1
#include <sys/mman.h> /* mmap / munmap / madvise */
#include <unistd.h>   /* sysconf(_SC_PAGESIZE) */

static size_t a_get_page_size();

#else
#error "unsupported platform, need mmap or alternative"
#endif
