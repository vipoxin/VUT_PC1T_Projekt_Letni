#pragma once

#include <stddef.h> /* size_t */

#define A_DEF_ARENA_MEM_SIZE 1024 * 1024 // 1MB

size_t a_get_page_size();
size_t a_get_max_avail_mem();

#if defined(_WIN32) || defined(_WIN64)
#define A_ALLOC_PLATFORM_WINDOWS 1
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#elif defined(__APPLE__) && defined(__MACH__)
#define A_ALLOC_PLATFORM_MACOS 1
#include <sys/mman.h> /* mmap / munmap (MAP_ANON) */
#include <unistd.h>   /* sysconf(_SC_PAGESIZE) */

#elif defined(__linux__) || defined(__unix__)
#define A_ALLOC_PLATFORM_POSIX 1
#include <sys/mman.h> /* mmap / munmap / madvise */
#include <unistd.h>   /* sysconf(_SC_PAGESIZE) */
#else
#error "unsupported platform, need mmap or alternative"
#endif
