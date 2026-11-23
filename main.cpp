#include <iostream>
#include "/include/parser.h"
#include "/include/mathcore.h"
#include "/include/input.h"
#include "/include/history.h"

using namespace std;

int main() {
    char* vstup = nullptr;
    double a = 0;
    double* vysledek = &a;
    int i = 0;
    vstup = vstup1();

    int chyba = hlavniretezec(vstup, &i, vysledek);
    zapis(vstup,vysledek)
    if (chyba == 0) {
        printf("=%lf\n", *vysledek);
    }
    else {
        printf("Chyba parseru: %d\n", chyba);
    }

    free(vstup);

}

