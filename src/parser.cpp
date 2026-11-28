#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>
#include <cstring>

#include "include/mathcore.h"
#include "include/pomoctparser.h"

enum class Stav {//seznam konstant pouzivame pro overeni, ze zapis vyrazu je ve spravnem poradi (neni napr. *1+1***)
    OcekavaCislo,
    OcekavaOperator
};

int retezec(char* vstup, int delka, double* vysledek) {

    if (vstup == nullptr || vysledek == nullptr)
        return 1;

    int hi = 0;//hlavni index posouva v poli vstupu
    int pocetCisel = 0;
    int pocetOperatoru = 0;

    double cisla1[100] = {};// Pole pro maximálně 100 načtených čísel.
    char operatory1[100] = {};//pole operatoru z stringu omezeni na 99 operatoru

    Stav stav = Stav::OcekavaCislo; // Na začátku výrazu očekáváme číslo.

    while (hi < delka && vstup[hi] != '\0') {//cyklus probiha dokud jsme nedosli na konec retezce nebo na jeho delku

        if (stav == Stav::OcekavaCislo) {//zajistuje spravne stridani cisel a operatoru

            if (pocetCisel >= 100) // Pokud jsme dosáhli maximálního počtu čísel, vrátíme chybu.
                return 4;

            // Načítání čísla včetně případného záporného nebo kladného znaménka
            if (isdigit((unsigned char)vstup[hi]) ||
                ((vstup[hi] == '-' || vstup[hi] == '+') &&
                    hi + 1 < delka &&
                    isdigit((unsigned char)vstup[hi + 1]))) {

                int pocet = 0;//incializujeme si pocet

                cisla1[pocetCisel] = cisla(vstup + hi, &pocet);// Načteme číslo ze vstupního řetězce a uložíme ho do pole.

                if (pocet == 0)//kdyz pocet znaku je 0 tak vrati jednicku
                    return 1;

                hi += pocet;//pricteme k hi pocet kvuli posunuti o dane cislo
                pocetCisel++;//pricte k poctu cisel jednicku
            }
            else if (isalpha((unsigned char)vstup[hi])) {//pokud narazime na pismeno, predpokladame ze jde o matematickou funkci

                int chyba = funkce(vstup, &hi, &cisla1[pocetCisel]);// Zpracujeme matematickou funkci a její výsledek uložíme do pole čísel.
                if (chyba != 0)
                    return chyba;// vrati cislo chyby

                pocetCisel++;//pricte jednicku k pocetCisel
            }
            else {
                return 1;//kdyz to nebude ani funkce ani cislo tak vrati jednicku
            }

            stav = Stav::OcekavaOperator;//prepiseme stav na operator
        }
        else {

            char op = operatory(vstup, &hi);// Načteme matematický operátor a posuneme hlavní index.

            if (op == '$')//jde o error stav vrati 2
                return 2;

            if (pocetOperatoru >= 99)//pokud jsme dosahli maximalniho poctu operatoru, vratime chybu
                return 4;

            operatory1[pocetOperatoru] = op;//ulozime do pole operatoru nalezeny operator
            pocetOperatoru++;

            stav = Stav::OcekavaCislo;// vratime ze ocekavame cislo
        }
    }

    if (stav == Stav::OcekavaCislo)// kdyz na konci vyrazu zbyl operator
        return 3;

    if (pocetCisel == 0)
        return 1;

    if (pocetCisel != pocetOperatoru + 1)//kdyz neni pocet cisel o jeden vetsi nez pocet operatoru
        return 1;//vrati jedna

    *vysledek = vypocet(cisla1, operatory1, pocetOperatoru);//volame funkci pro vypocet

    return 0;
}

int hlavniretezec(char* vstup, int* i, double* vysledek) {//tuhle funkci mame kvuli vyrazum se zavorkami
    
    if (vstup == nullptr || vysledek == nullptr || i == nullptr)// Kontrolujeme, zda některý z předaných ukazatelů není nullptr.
        return 1;

    int delka = strlen(vstup);// Zjistíme délku vstupního řetězce bez ukončovacího znaku '\0'.

    if (delka == 0)//kdyz nema zadnou delku vrati jednicku
        return 1;

    // Najdeme nejvnitřnější matematickou závorku,
    // která není součástí názvu funkce.
    int hloubka = 0;
    int zacatek = -1;
    int konec = -1;
    int hloubkaZacatku = 0;

    for (int a = 0; a < delka; a++) {//prochazime string

        if (vstup[a] == '(') {//kdyz narazi na znak ( pridame k hloubce jednicku
            hloubka++;

            // predpokladame ze zavorka neni s funkci
            bool zavorkaFunkce = false;

            int p = a - 1;//posuneme se na predeslou pozici abych zjistil jestli jde o funkci nebo ne

            while (p >= 0 && isspace((unsigned char)vstup[p]))
                p--;//jestli ma bily znak odecte p

            if (p >= 0 && isalpha((unsigned char)vstup[p]))
                zavorkaFunkce = true;
            //jestli je pred zavorkou pismenko predpokladame ze jde o funkci

            if (!zavorkaFunkce && zacatek == -1) {
                zacatek = a;
                hloubkaZacatku = hloubka;
            }
        }

        else if (vstup[a] == ')') {

            if (hloubka <= 0)//kontrolujeme jestli existuje odpovidajici oteviraci zavorka
                return 1;

            hloubka--;

            if (zacatek != -1 && hloubka == hloubkaZacatku - 1) {//kdyz jsme se vratili na hloubku pred oteviraci zavorkou, nasli jsme jeji konec
                konec = a;
                break;
            }
        }
    }

    // Nevyvážené závorky
    if (zacatek == -1 && hloubka != 0)//pokud jsme nenasli matematickou zavorku a hloubka neni 0, zustala nektera zavorka neuzavrena
        return 1;

    if (zacatek != -1 && konec == -1)//pokud jsme nasli oteviraci zavorku, ale nenasli jeji odpovidajici konec
        return 1;

    // Našli jsme matematickou závorku
    if (zacatek != -1 && konec != -1) {

        char pomoc2[100] = {};//zalozime pole pomoc2

        int pk = konec - zacatek - 1;//spocitame pocet znaku uvnitr zavorky

        if (pk <= 0)
            return 1;

        if (pk >= 100)
            return 4;

        for (int a = 0; a < pk; a++) {//od zacatku zavorky do konce zavorky
            pomoc2[a] = vstup[zacatek + 1 + a];//ulozime vnitrek zavorky
        }

        pomoc2[pk] = '\0';//pridame ukonceni stringu

        double mezivysledek = 0;
        int vnitrniIndex = 0;//definujeme index pro praci s stringem vzniklym z obsahu zavorky

        int chyba = hlavniretezec(//zavolame funkci pro zpracovani obsahu zavorky
            pomoc2,
            &vnitrniIndex,
            &mezivysledek
        );

        if (chyba != 0)//osetrime spatne zadani vnitřku zavorky
            return chyba;

        char pomoc1[100] = {};//definujeme druhe pomocne pole

        int k = 0;//index

        // Část před závorkou
        for (int a = 0; a < zacatek; a++) {

            if (k >= 99)
                return 4;

            pomoc1[k++] = vstup[a];//dame to co bylo pred zavorkou do samostatneho stringu
        }

        // Výsledek závorky
        int n = snprintf(// tahle funkce prida na misto puvodni zavorky cislo
            pomoc1 + k,
            sizeof(pomoc1) - k,
            "%.15g",
            mezivysledek
        );

        if (n < 0 || n >= (int)(sizeof(pomoc1) - k))//kontrolujeme jestli se vysledek vesel do pole
            return 4;

        k += n;

        // Část za závorkou
        for (int a = konec + 1; a < delka; a++) {//provedeme to stejny akorat za zavorkou

            if (k >= 99)
                return 4;

            pomoc1[k++] = vstup[a];
        }

        pomoc1[k] = '\0';

        int novei = 0;

        return hlavniretezec(pomoc1, &novei, vysledek);//znovu zavolame funkci nad upravenym retezcem, abychom zpracovali dalsi zavorky
    }

    // Žádné matematické závorky.
    // Zůstávají zde závorky funkcí, které zpracuje funkce().
    *i = 0;

    return retezec(vstup, delka, vysledek);
}