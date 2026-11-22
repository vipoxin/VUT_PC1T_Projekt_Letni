<<<<<<< HEAD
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
=======
﻿
#include "include/history.h"
#include "include/input.h"
#include "include/mathcore.h"
#include "include/parser.h"
#include <iostream>
#include <string.h>

using namespace std;

int main()
{

        char   *vstup = nullptr;
        double  a = 0;
        double *vysledek = &a;

        while (true) {

                vstup = vstup1();

                if (vstup == nullptr)
                        continue;

                if (vstup[0] == '\0') {
                        free(vstup);
                        continue;
                }

                break;
        }

        printf("Zadal jsi: %s\n", vstup);

        int delka = strlen(vstup);

        int chyba = retezec(vstup, delka, vysledek);
        printf("=%lf", *vysledek);

        if (chyba == 0) {

                zapis(vstup, vysledek);
        } else {
                printf("Chyba parseru: %d\n", chyba);
        }

        free(vstup);

        return 0;
}
>>>>>>> devo
