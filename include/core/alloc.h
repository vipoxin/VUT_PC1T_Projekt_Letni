#pragma once

#define KB 1024
#define MB (1024 * KB)
#define GB (1024 * MB)

#define A_DEFAULT_ARENA_MEM_SIZE (5 * KB)
#define A_DEFAULT_ARENA_STEP (4 * KB) // Tweak it u lil dummie, usual page size
#define A_DEFAULT_MIN_ARENA_STEP KB

#ifndef A_BASE_PTR
#define A_BASE_PTR a_base_ptr
#endif

#define A_PTR_B_OFFSET(p) (uintptr_t)A_BASE_PTR + p          // Get actual pointer to an object
#define A_PTR_OFFSET(base, p) (uintptr_t)base + (uintptr_t)p // Get an acutal pointer with custom offset
