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
