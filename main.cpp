#include "include/history.h"
#include "include/input.h"
#include "include/mathcore.h"
#include "include/parser.h"
#include <iostream>
#include <map>
#include <string>

using namespace std;

int main()
{
        char   *vstup = nullptr;
        double  a = 0;
        double *vysledek = &a;
        int     i = 0;
        vstup = vstup1();

        int chyba = hlavniretezec(vstup, &i, vysledek);
        zapis(vstup, vysledek);
        if (chyba == 0) {
                printf("=%lf\n", *vysledek);
        } else {
                printf("Chyba parseru: %d\n", chyba);
        }

        free(vstup);
        auto Mapa = new std::map<std::string, double (*)(const char *)>;
}
