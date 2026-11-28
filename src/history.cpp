#include <cstdio>
#include <iostream>

void zapis(char* vstup, double* vysledek)
{
    FILE* f = fopen("historie.txt", "a");

    if (f == NULL) {
        printf("Nepodarilo se otevrit soubor.");
        return;
    }

    fputs(vstup, f);
    fputc('=', f);
    fprintf(f, "%.15g\n", *vysledek);

    fclose(f);
}

void zapisKVD(char* vstup, double* v)
{
    FILE* f = fopen("historie.txt", "a");

    if (f == NULL) {
        printf("Nepodarilo se otevrit soubor.");
        return;
    }

    fprintf(f, "%s=", vstup);

    fprintf(f, "%.15g + %.15gi; ", v[0], v[1]);
    fprintf(f, "%.15g + %.15gi\n", v[2], v[3]);

    fclose(f);
}
struct vysledek {
    double r;
    double phi;
};
void zapisgon(char* vstup, struct vysledek w)
{
    FILE* f = fopen("historie.txt", "a");

    if (f == NULL) {
        printf("Nepodarilo se otevrit soubor.");
        return;
    }

    fprintf(f, "%s=", vstup);
    fprintf(f, "%.15g(cos(%.15g) + i*sin(%.15g))\n",
        w.r, w.phi, w.phi);

    fclose(f);
}
