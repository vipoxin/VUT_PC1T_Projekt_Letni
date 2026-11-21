// testovani.cpp: Definuje vstupní bod pro aplikaci.
//
#include "iostream"
#include "mathcore.h"
#include "input.h"

using namespace std;

int main() {
    
    char* vstup;
  

    while (true) {
        vstup = vstup1();

        if (vstup == nullptr) continue;

        if (vstup[0] == '\0') {
            free(vstup);
            continue;
        }

        break;
    }

    printf("Zadal jsi: %s %lf\n", vstup,*PI);

    

    return 0;
}

 
