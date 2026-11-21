#include <iostream>
#include <cstdio>



void zapis(char* vstup, char* vysledek) {
    FILE* f = nullptr;

    fopen_s(&f, "..\\..\\..\\historie.txt", "a");

    if (f == nullptr) {
        printf("Nepodarilo se otevrit soubor.");
        return;
    }

    fputs(vstup, f);
    fputc('=', f);
    fputs(vysledek, f);

    fclose(f);
}
