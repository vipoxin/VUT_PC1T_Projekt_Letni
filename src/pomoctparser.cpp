#include "include/mathcore.h"
#include "include/parser.h"
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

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

        if (vstup[*i] == '+' || vstup[*i] == '-' || vstup[*i] == '*' || vstup[*i] == '/' || vstup[*i] == '^') {

                char op = vstup[*i];
                (*i)++;

                return op;
        }

        return '$';
}

int funkce(char *vstup, int *i, double *vysledek)
{
        char    pomocna[100] = {};
        double *vysledek1;
        double  g = 0;
        vysledek1 = &g;
        int *k;
        int  v = 0;
        k = &v;
        // Inverzni goniometricke funkce
        if (strncmp(vstup + *i, "arcsin", 6) == 0) {
                *i += 6;

                if (vstup[*i] != '(')
                        return 1;
                (*i)++;

                while (vstup[*i] != ')' && vstup[*i] != '\0') {
                        if (*k >= 99)
                                return 2;
                        pomocna[(*k)++] = vstup[*i];
                        (*i)++;
                }

                if (vstup[*i] != ')')
                        return 1;
                (*i)++;
                pomocna[*k] = '\0';
                hlavniretezec(pomocna, k, vysledek1);
                int    p = 0;
                double v = arcsin(*vysledek1);
                *vysledek = v;
                return 0;
        }

        if (strncmp(vstup + *i, "arccos", 6) == 0) {
                *i += 6;

                if (vstup[*i] != '(')
                        return 1;
                (*i)++;

                while (vstup[*i] != ')' && vstup[*i] != '\0') {
                        if (*k >= 99)
                                return 2;
                        pomocna[(*k)++] = vstup[*i];
                        (*i)++;
                }

                if (vstup[*i] != ')')
                        return 1;
                (*i)++;
                pomocna[(*k)] = '\0';

                int p = 0;
                hlavniretezec(pomocna, k, vysledek1);
                double v = arccos(*vysledek1);
                *vysledek = v;
                return 0;
        }

        if (strncmp(vstup + *i, "arctg", 5) == 0) {
                *i += 5;

                if (vstup[*i] != '(')
                        return 1;
                (*i)++;

                while (vstup[*i] != ')' && vstup[*i] != '\0') {
                        if (*k >= 99)
                                return 2;
                        pomocna[(*k)++] = vstup[*i];
                        (*i)++;
                }

                if (vstup[*i] != ')')
                        return 1;
                (*i)++;
                pomocna[*k] = '\0';

                int p = 0;
                hlavniretezec(pomocna, k, vysledek1);
                double v = arctg(*vysledek1);
                *vysledek = v;
                return 0;
        }

        // Zakladni goniometricke funkce
        if (strncmp(vstup + *i, "sin", 3) == 0) {
                *i += 3;

                if (vstup[*i] != '(')
                        return 1;
                (*i)++;

                while (vstup[*i] != ')' && vstup[*i] != '\0') {
                        if (*k >= 99)
                                return 2;
                        pomocna[(*k)++] = vstup[*i];
                        (*i)++;
                }

                if (vstup[*i] != ')')
                        return 1;
                (*i)++;
                pomocna[*k] = '\0';

                int p = 0;
                hlavniretezec(pomocna, k, vysledek1);
                double v = sinus(*vysledek1);
                *vysledek = v;
                return 0;
        }

        if (strncmp(vstup + *i, "cos", 3) == 0) {
                *i += 3;

                if (vstup[*i] != '(')
                        return 1;
                (*i)++;

                while (vstup[*i] != ')' && vstup[*i] != '\0') {
                        if (*k >= 99)
                                return 2;
                        pomocna[(*k)++] = vstup[*i];
                        (*i)++;
                }

                if (vstup[*i] != ')')
                        return 1;
                (*i)++;
                pomocna[*k] = '\0';

                int p = 0;
                hlavniretezec(pomocna, k, vysledek1);
                double v = cosinus(*vysledek1);
                *vysledek = v;
                return 0;
        }

        if (strncmp(vstup + *i, "tg", 2) == 0) {
                *i += 2;

                if (vstup[*i] != '(')
                        return 1;
                (*i)++;

                while (vstup[*i] != ')' && vstup[*i] != '\0') {
                        if (*k >= 99)
                                return 2;
                        pomocna[(*k)++] = vstup[*i];
                        (*i)++;
                }

                if (vstup[*i] != ')')
                        return 1;
                (*i)++;
                pomocna[*k] = '\0';

                hlavniretezec(pomocna, k, vysledek1);
                double v = tangens(*vysledek1);
                *vysledek = v;
                return 0;
        }
        // Dekadicky logaritmus
        if (strncmp(vstup + *i, "log10", 5) == 0) {
                *i += 5;

                if (vstup[*i] != '(')
                        return 1;

                (*i)++;

                while (vstup[*i] != ')' && vstup[*i] != '\0') {
                        if (*k >= 99)
                                return 2;

                        pomocna[(*k)++] = vstup[*i];
                        (*i)++;
                }

                if (vstup[*i] != ')')
                        return 1;

                (*i)++;
                pomocna[*k] = '\0';

                int    p = 0;
                double x = hlavniretezec(pomocna, k, vysledek1);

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

                // První argument x
                while (vstup[*i] != ',' && vstup[*i] != '\0') {
                        if (*k >= 99)
                                return 2;

                        pomocna[(*k)++] = vstup[*i];
                        (*i)++;
                }

                if (vstup[*i] != ',')
                        return 1;

                pomocna[*k] = '\0';

                int    p = 0;
                double x = cisla(pomocna, &p);

                if (p == 0 || pomocna[p] != '\0')
                        return 1;

                // Druhý argument y
                (*i)++;

                while (vstup[*i] != ')' && vstup[*i] != '\0') {
                        if (*k >= 99)
                                return 2;

                        pomocna[(*k)++] = vstup[*i];
                        (*i)++;
                }

                if (vstup[*i] != ')')
                        return 1;

                pomocna[*k] = '\0';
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
        if (strncmp(vstup + *i, "fac", 3) == 0) {
                *i += 3;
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
                if (x < 0 || x != (double)(long)x)
                        return 5;

                *vysledek = factorial((long)x);
                return 0;
        }

        return 3;
}
double vypocet(double *r, char *o, int pocet)
{

        if (pocet < 0)
                return NAN; // Changed to constant

        // 1. Mocniny zprava doleva
        for (int i = pocet - 1; i >= 0; i--) {

                if (o[i] == '^') {

                        r[i] = mocnina(r[i], r[i + 1]);

                        for (int j = i + 1; j < pocet; j++) {
                                r[j] = r[j + 1];
                        }

                        for (int j = i; j < pocet - 1; j++) {
                                o[j] = o[j + 1];
                        }

                        pocet--;
                }
        }

        // 2. Násobení a dělení
        int i = 0;

        while (i < pocet) {

                if (o[i] != '*' && o[i] != '/') {
                        i++;
                        continue;
                }

                if (o[i] == '*') {
                        r[i] = krat(r[i], r[i + 1]);
                } else {
                        if (r[i + 1] == 0)
                                return NAN;

                        r[i] = deleno(r[i], r[i + 1]);
                }

                for (int j = i + 1; j < pocet; j++) {
                        r[j] = r[j + 1];
                }

                for (int j = i; j < pocet - 1; j++) {
                        o[j] = o[j + 1];
                }

                pocet--;
        }

        // 3. Sčítání a odčítání
        double vysledek = r[0];

        for (int i = 0; i < pocet; i++) {

                if (o[i] == '+') {
                        vysledek = plus(vysledek, r[i + 1]);
                } else if (o[i] == '-') {
                        vysledek -= r[i + 1];
                } else {
                        return NAN;
                }
        }

        return vysledek;
}
