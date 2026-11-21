#include <iostream>
#include <cstdio>
#include <direct.h>

void zapis(char* vstup) {
    FILE* f = nullptr;

    char cesta[512];
    _getcwd(cesta, sizeof(cesta));

    printf("Pracovni adresar: %s\n", cesta);

    errno_t chyba = fopen_s(&f, "..\\..\\..\\historie.txt", "a");

    if (chyba != 0 || f == nullptr) {
        printf("Chyba otevreni: %d\n", (int)chyba);
        return;
    }

    fprintf(f, "%s=\n", vstup);

    fclose(f);

    printf("Ulozeno do: %s\\storie.txt\n", cesta);
}
