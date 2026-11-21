// testovani.cpp: Definuje vstupní bod pro aplikaci.
//
#include "iostream"
#include "mathcore.h"
#include "vstup.h"
#include "historie.h"
using namespace std;
int main() {
    char b = '10';
    char* vstup = nullptr;
    char* vysledek = &b;
    while (true) {
        vstup = vstup1();

        if (vstup == nullptr) continue;

        if (vstup[0] == '\0') {
            free(vstup);
            continue;
        }

        break;
    }

    printf("Zadal jsi: %s \n", vstup);

    zapis(vstup,vysledek);

    free(vstup);

    return 0;
}


    

    return 0;
}

 
