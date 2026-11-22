#include <cstdio>
#include <iostream>

void zapis(char *vstup, double *vysledek)
{
        FILE *f = nullptr;

        f = fopen("..\\..\\..\\historie.txt", "a");

        if (f == NULL) {
                printf("Nepodarilo se otevrit soubor.");
                return;
        }

        fputs(vstup, f);
        fputc('=', f);
        fprintf(f, "%.15g\n", *vysledek);

        fclose(f);
}
