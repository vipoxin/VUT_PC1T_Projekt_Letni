#pragma once

#include <stddef.h> /* size_t */

#define A_DEF_ARENA_MEM_SIZE 1024 * 1024 // 1MB

static size_t a_get_page_size();
static size_t a_get_max_avail_mem();

#if defined(_WIN32) || defined(_WIN64)
#define A_ALLOC_PLATFORM_WINDOWS 1
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#elif defined(__linux__) || defined(__unix__) || defined(__APPLE__)
#define A_ALLOC_PLATFORM_POSIX 1
#include <sys/mman.h> /* mmap / munmap / madvise */
#include <unistd.h>   /* sysconf(_SC_PAGESIZE) */
static size_t a_get_max_avail_mem()
{
}

#else
#error "unsupported platform, need mmap or alternative"
#endif
