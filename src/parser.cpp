
#include <cstring>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#include "include/mathcore.h"
#include "include/pomoctparser.h"

enum class Stav { OcekavaCislo, OcekavaOperator };

// Vstup: řetězec a jeho délka
// Výstup: vypočítaný výsledek
int retezec(char *vstup, int delka, double *vysledek)
{

        int    hi = 0;
        int    pocetCisel = 0;
        int    pocetOperatoru = 0;

        double cisla1[100] = {};
        char   operatory1[100] = {};

        Stav   stav = Stav::OcekavaCislo;

        while (hi < delka && vstup[hi] != '\0') {

                if (stav == Stav::OcekavaCislo) {

                        if (pocetCisel >= 100)
                                return 4;

                        if (isdigit((unsigned char)vstup[hi])) {

                                int pocet = 0;

                                cisla1[pocetCisel] = cisla(vstup + hi, &pocet);

                                if (pocet == 0)
                                        return 1;

                                hi += pocet;
                                pocetCisel++;
                        } else if (isalpha((unsigned char)vstup[hi])) {

                                int chyba = funkce(vstup, &hi, &cisla1[pocetCisel]);

                                if (chyba != 0)
                                        return chyba;

                                pocetCisel++;
                        } else {
                                return 1;
                        }

                        stav = Stav::OcekavaOperator;
                } else {

                        char op = operatory(vstup, &hi);

                        if (op == '$')
                                return 2;

                        if (pocetOperatoru >= 99)
                                return 4;

                        operatory1[pocetOperatoru] = op;
                        pocetOperatoru++;

                        stav = Stav::OcekavaCislo;
                }
        }

        if (pocetCisel == 0)
                return 1;

        if (stav == Stav::OcekavaCislo)
                return 3;

        if (pocetCisel != pocetOperatoru + 1)
                return 1;

        // DŮLEŽITÉ: předáváme skutečný počet operátorů
        *vysledek = vypocet(cisla1, operatory1, pocetOperatoru);

        return 0;
}

int hlavniretezec(char *vstup, int *i, double *vysledek)
{

        if (vstup == nullptr || vysledek == nullptr || i == nullptr)
                return 1;

        int delka = strlen(vstup);

        if (delka == 0)
                return 1;

        // Najdeme nejvnitřnější matematickou závorku,
        // která není součástí názvu funkce.
        int hloubka = 0;
        int zacatek = -1;
        int konec = -1;

        for (int a = 0; a < delka; a++) {

                if (vstup[a] == '(') {
                        hloubka++;

                        // Závorka funkce: před ní je písmeno.
                        bool zavorkaFunkce = false;

                        int  p = a - 1;

                        while (p >= 0 && isspace((unsigned char)vstup[p]))
                                p--;

                        if (p >= 0 && isalpha((unsigned char)vstup[p]))
                                zavorkaFunkce = true;

                        if (!zavorkaFunkce && zacatek == -1) {
                                zacatek = a;
                        }
                }

                else if (vstup[a] == ')') {

                        if (hloubka <= 0)
                                return 1;

                        hloubka--;

                        if (zacatek != -1 && hloubka == 0) {
                                konec = a;
                                break;
                        }
                }
        }

        // Nevyvážené závorky
        if (hloubka != 0)
                return 1;

        // Našli jsme matematickou závorku
        if (zacatek != -1 && konec != -1) {

                char pomoc2[100] = {};

                int  pk = konec - zacatek - 1;

                if (pk <= 0 || pk >= 100)
                        return 4;

                for (int a = 0; a < pk; a++) {
                        pomoc2[a] = vstup[zacatek + 1 + a];
                }

                pomoc2[pk] = '\0';

                double mezivysledek = 0;
                int    vnitrniIndex = 0;

                int    chyba = hlavniretezec(pomoc2, &vnitrniIndex, &mezivysledek);

                if (chyba != 0)
                        return chyba;

                char pomoc1[100] = {};

                int  k = 0;

                // Část před závorkou
                for (int a = 0; a < zacatek; a++) {

                        if (k >= 99)
                                return 4;

                        pomoc1[k++] = vstup[a];
                }

                // Výsledek závorky
                int n = snprintf(pomoc1 + k, sizeof(pomoc1) - k, "%.15g", mezivysledek);

                k += n;

                // Část za závorkou
                for (int a = konec + 1; a < delka; a++) {

                        if (k >= 99)
                                return 4;

                        pomoc1[k++] = vstup[a];
                }

                pomoc1[k] = '\0';

                int novei = 0;

                return hlavniretezec(pomoc1, &novei, vysledek);
        }

        // Žádné matematické závorky.
        // Zůstávají zde závorky funkcí, které zpracuje funkce().
        *i = 0;

        return retezec(vstup, delka, vysledek);
}
