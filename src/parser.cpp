<<<<<<< HEAD
#include "include/core/parser.hpp"
=======
#include "include/mathcore.h"
#include <cstring>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>


int  vc = 0;
int *k = &vc;
int  ik = 0;
int *j = &ik;
int  mk = 0;
int *f = &mk;
enum class Stav { OcekavaCislo, OcekavaOperator };
enum class Funkce {
        sin,
        cos,
        tg,
        log,
        cotg,
        ln,
        arcsin,
        arccos,
        arctg,
        Sqrt,
        log10,
        Neznama
};

// vstup retezec a jeho delka
// vystup pole realnych cisel, pole operatoru mezi nimi
// velikost techto poli, chybova hlaska

double cisla(char *text, int *j)
{
        char  cislap[100] = {};
        char *konec;
        int   i = 0;

        while (isdigit((unsigned char)text[*j])) {
                cislap[i++] = text[*j];
                (*j)++;
        }

        if (text[*j] == '.') {
                cislap[i++] = text[*j];
                (*j)++;

                while (isdigit((unsigned char)text[*j])) {
                        cislap[i++] = text[*j];
                        (*j)++;
                }
        }

        if (text[*j] == 'e' || text[*j] == 'E') {
                cislap[i++] = text[*j];
                (*j)++;

                if (text[*j] == '-' || text[*j] == '+') {
                        cislap[i++] = text[*j];
                        (*j)++;
                }

                if (!isdigit((unsigned char)text[*j]))
                        return 0;

                while (isdigit((unsigned char)text[*j])) {
                        cislap[i++] = text[*j];
                        (*j)++;
                }
        }

        cislap[i] = '\0';

        double x = strtod(cislap, &konec);

        return x;
}

char operatory(char *vstup, int *i)
{

        if (vstup[*i] == '+' || vstup[*i] == '-' || vstup[*i] == '*' ||
            vstup[*i] == '/' || vstup[*i] == '^') {

                char op = vstup[*i];
                (*i)++;

                return op;
        }

        return '$';
}

int funkce(char *vstup, int *i, double *vysledek)
{
        char pomocna[100] = {};

        // Inverzni goniometricke funkce
        if (strncmp(vstup + *i, "arcsin", 6) == 0) {
                *i += 6;
                int k = 0;

                if (vstup[*i] != '(')
                        return 1;
                (*i)++;

                while (vstup[*i] != ')' && vstup[*i] != '\0') {
                        if (k >= 99)
                                return 2;
                        pomocna[k++] = vstup[*i];
                        (*i)++;
                }

                if (vstup[*i] != ')')
                        return 1;
                (*i)++;
                pomocna[k] = '\0';

                int    p = 0;
                double v = arcsin(cisla(pomocna, &p));
                *vysledek = v;
                return 0;
        }

        if (strncmp(vstup + *i, "arccos", 6) == 0) {
                *i += 6;
                int k = 0;

                if (vstup[*i] != '(')
                        return 1;
                (*i)++;

                while (vstup[*i] != ')' && vstup[*i] != '\0') {
                        if (k >= 99)
                                return 2;
                        pomocna[k++] = vstup[*i];
                        (*i)++;
                }

                if (vstup[*i] != ')')
                        return 1;
                (*i)++;
                pomocna[k] = '\0';

                int    p = 0;
                double v = arccos(cisla(pomocna, &p));
                *vysledek = v;
                return 0;
        }

        if (strncmp(vstup + *i, "arctg", 5) == 0) {
                *i += 5;
                int k = 0;

                if (vstup[*i] != '(')
                        return 1;
                (*i)++;

                while (vstup[*i] != ')' && vstup[*i] != '\0') {
                        if (k >= 99)
                                return 2;
                        pomocna[k++] = vstup[*i];
                        (*i)++;
                }

                if (vstup[*i] != ')')
                        return 1;
                (*i)++;
                pomocna[k] = '\0';

                int    p = 0;
                double v = arctg(cisla(pomocna, &p));
                *vysledek = v;
                return 0;
        }

        // Zakladni goniometricke funkce
        if (strncmp(vstup + *i, "sin", 3) == 0) {
                *i += 3;
                int k = 0;

                if (vstup[*i] != '(')
                        return 1;
                (*i)++;

                while (vstup[*i] != ')' && vstup[*i] != '\0') {
                        if (k >= 99)
                                return 2;
                        pomocna[k++] = vstup[*i];
                        (*i)++;
                }

                if (vstup[*i] != ')')
                        return 1;
                (*i)++;
                pomocna[k] = '\0';

                int    p = 0;
                double v = sinus(cisla(pomocna, &p));
                *vysledek = v;
                return 0;
        }

        if (strncmp(vstup + *i, "cos", 3) == 0) {
                *i += 3;
                int k = 0;

                if (vstup[*i] != '(')
                        return 1;
                (*i)++;

                while (vstup[*i] != ')' && vstup[*i] != '\0') {
                        if (k >= 99)
                                return 2;
                        pomocna[k++] = vstup[*i];
                        (*i)++;
                }

                if (vstup[*i] != ')')
                        return 1;
                (*i)++;
                pomocna[k] = '\0';

                int    p = 0;
                double v = cosinus(cisla(pomocna, &p));
                *vysledek = v;
                return 0;
        }

        if (strncmp(vstup + *i, "tg", 2) == 0) {
                *i += 2;
                int k = 0;

                if (vstup[*i] != '(')
                        return 1;
                (*i)++;

                while (vstup[*i] != ')' && vstup[*i] != '\0') {
                        if (k >= 99)
                                return 2;
                        pomocna[k++] = vstup[*i];
                        (*i)++;
                }

                if (vstup[*i] != ')')
                        return 1;
                (*i)++;
                pomocna[k] = '\0';

                int    p = 0;
                double v = tangens(cisla(pomocna, &p));
                *vysledek = v;
                return 0;
        }
        // Dekadicky logaritmus
        if (strncmp(vstup + *i, "log10", 5) == 0) {
                *i += 5;

                if (vstup[*i] != '(')
                        return 1;

                (*i)++;

                int k = 0;

                while (vstup[*i] != ')' && vstup[*i] != '\0') {
                        if (k >= 99)
                                return 2;

                        pomocna[k++] = vstup[*i];
                        (*i)++;
                }

                if (vstup[*i] != ')')
                        return 1;

                (*i)++;
                pomocna[k] = '\0';

                int    p = 0;
                double x = cisla(pomocna, &p);

                if (p == 0 || pomocna[p] != '\0' || x <= 0)
                        return 5;

                *vysledek = log10(x);
                return 0;
        }

        // Logaritmus o libovolném základu: log(x,y)
        if (strncmp(vstup + *i, "log", 3) == 0) {
                *i += 3;

                if (vstup[*i] != '(')
                        return 1;

                (*i)++;

                int k = 0;

                // První argument x
                while (vstup[*i] != ',' && vstup[*i] != '\0') {
                        if (k >= 99)
                                return 2;

                        pomocna[k++] = vstup[*i];
                        (*i)++;
                }

                if (vstup[*i] != ',')
                        return 1;

                pomocna[k] = '\0';

                int    p = 0;
                double x = cisla(pomocna, &p);

                if (p == 0 || pomocna[p] != '\0')
                        return 1;

                // Druhý argument y
                (*i)++;
                k = 0;

                while (vstup[*i] != ')' && vstup[*i] != '\0') {
                        if (k >= 99)
                                return 2;

                        pomocna[k++] = vstup[*i];
                        (*i)++;
                }

                if (vstup[*i] != ')')
                        return 1;

                pomocna[k] = '\0';
                (*i)++;

                p = 0;
                double y = cisla(pomocna, &p);

                if (p == 0 || pomocna[p] != '\0')
                        return 1;

                if (x <= 0 || y <= 0 || y == 1)
                        return 5;

                *vysledek = log10(x) / log10(y);

                return 0;
        }
        if (strncmp(vstup + *i, "ln", 2) == 0) {
                *i += 2;

                if (vstup[*i] != '(')
                        return 1;

                (*i)++;

                int k = 0;

                while (vstup[*i] != ')' && vstup[*i] != '\0') {
                        if (k >= 99)
                                return 2;

                        pomocna[k++] = vstup[*i];
                        (*i)++;
                }

                if (vstup[*i] != ')')
                        return 1;

                (*i)++;
                pomocna[k] = '\0';

                int    p = 0;
                double x = cisla(pomocna, &p);

                if (p == 0 || pomocna[p] != '\0')
                        return 1;

                if (x <= 0)
                        return 5;

                *vysledek = ln(x);

                return 0;
        }

        return 3;
}

double vypocet(double *r, char *o)
{

        // Mocniny zprava doleva
        for (int i2 = *k; i2 > 0; i2--) {

                if (o[i2 - 1] == '^') {
                        r[i2 - 1] = mocnina(r[i2 - 1], r[i2]);
                        o[i2 - 1] = '*';
                        r[i2] = 1;
                }
        }

        // Násobení a dělení zleva doprava
        for (int i2 = 0; i2 < *k; i2++) {

                if (o[i2] == '*') {
                        r[i2] = krat(r[i2], r[i2 + 1]);
                        o[i2] = '+';
                        r[i2 + 1] = 0;
                } else if (o[i2] == '/') {

                        if (r[i2 + 1] == 0)
                                return NAN1;

                        r[i2] = deleno(r[i2], r[i2 + 1]);
                        o[i2] = '+';
                        r[i2 + 1] = 0;
                }

                // Sčítání a odčítání
                for (int i2 = 0; i2 < *k; i2++) {

                        if (o[i2] == '+') {
                                r[i2 + 1] = plus(r[i2], r[i2 + 1]);
                        } else if (o[i2] == '-') {
                                r[i2 + 1] = r[i2] - r[i2 + 1];
                        }
                }

                return r[*k];
        }
}
int retezec(char *vstup, int delka, double *vysledek)
{
        int hi = 0;
        *j = 0;
        *k = 0;

        double cisla1[100] = {};
        char   operatory1[10] = {};

        Stav   stav = Stav::OcekavaCislo;

        while (hi < delka && vstup[hi] != '\0') {

                if (stav == Stav::OcekavaCislo) {

                        if (*j >= 100)
                                return 4;

                        if (isdigit((unsigned char)vstup[hi])) {
                                int pocet = 0;
                                cisla1[*j] = cisla(vstup + hi, &pocet);

                                if (pocet == 0)
                                        return 1;

                                hi += pocet;
                                (*j)++;
                        } else if (isalpha((unsigned char)vstup[hi])) {
                                int chyba = funkce(vstup, &hi, &cisla1[*j]);

                                if (chyba != 0)
                                        return chyba;

                                (*j)++;
                        } else {
                                return 1;
                        }

                        stav = Stav::OcekavaOperator;
                } else {
                        char op = operatory(vstup, &hi);

                        if (op == '$')
                                return 2;

                        if (*k >= 10)
                                return 4;

                        operatory1[*k] = op;
                        (*k)++;

                        stav = Stav::OcekavaCislo;
                }
        }

        if (stav == Stav::OcekavaCislo)
                return 3;

        *vysledek = vypocet(cisla1, operatory1);

        return 0;
}
>>>>>>> devo
