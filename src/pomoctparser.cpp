#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>
#include "mathcore.h"
#include "parser.h"
#include "input.h"
#include "history.h"
#include <cstring>


double cisla(char* text, int* j) {

    char cislap[100] = {};
    char* konec;
    int i = 0;

    // Načtení počátečního znaménka
    if (text[*j] == '-' || text[*j] == '+') {
        cislap[i++] = text[*j];
        (*j)++;
    }

    // Načtení celé části čísla
    while (isdigit((unsigned char)text[*j])) {
        cislap[i++] = text[*j];
        (*j)++;
    }

    // Načtení desetinné části
    if (text[*j] == '.') {
        cislap[i++] = text[*j];
        (*j)++;

        while (isdigit((unsigned char)text[*j])) {
            cislap[i++] = text[*j];
            (*j)++;
        }
    }

    // Načtení exponentu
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

char operatory(char* vstup, int* i) {

    if (vstup[*i] == '+' || vstup[*i] == '-' ||
        vstup[*i] == '*' || vstup[*i] == '/' ||
        vstup[*i] == '^') {

        char op = vstup[*i];
        (*i)++;

        return op;
    }

    return '$';
}


//Nacte jeden argument funkce.Vnorene zavorky a carky uvnitr nich ignoruje.
int nactiArgument(char* vstup, int* i, char* cil, int* pocet) {
    int hloubka = 0;

    while (vstup[*i] != '\0') {
        char znak = vstup[*i];

        // Carka nebo zavorka ukoncuje argument pouze mimo vnorenych zavorek.
        if (hloubka == 0 && (znak == ',' || znak == ')'))
            break;

        if (znak == '(')
            hloubka++;
        else if (znak == ')')
            hloubka--;

        if (*pocet >= 99)
            return 2;

        cil[(*pocet)++] = znak;
        (*i)++;
    }

    return 0;
}

int funkce(char* vstup, int* i, double* vysledek) {
    char pomocna[100] = {};
    double* vysledek1;
    double g = 0;
    vysledek1 = &g;
    int* k;
    int v = 0;
    k = &v;
    double j = 0;
    pi1();
    printf("TEXT: [%s]\n", vstup + *i);
    printf("INDEX: %d\n", *i);
    printf("POROVNANI: %d\n", strncmp(vstup + *i, "ftok", 4));
    auto nactiHodnotu = [&](double* hodnota, char oddelovac) -> int {
        char pomocna[100] = {};
        int pocet = 0;

        int chyba = nactiArgument(vstup, i, pomocna, &pocet);
        if (chyba != 0)
            return chyba;

        pomocna[pocet] = '\0';

        if (vstup[*i] != oddelovac)
            return 1;

        int pozice = 0;
        chyba = hlavniretezec(pomocna, &pozice, hodnota);

        if (chyba != 0)
            return chyba;

        (*i)++;
        return 0;
        };

   

 
    
    // Inverzni goniometricke funkce
    if (strncmp(vstup + *i, "arcsin", 6) == 0) { //kdyz prvni 6 znaku je arcsin tak se splni podminka
        *i += 6;//proto prictu sest


        if (vstup[*i] != '(') return 1;//kdyz po poslednim pismenu neni ( tak vrati 1
        (*i)++;

        if (nactiArgument(vstup, i, pomocna, k) == 2) return 2;

        if (vstup[*i] != ')') return 1;
        (*i)++;
        pomocna[*k] = '\0';
        int p = 0;
        hlavniretezec(pomocna, &p, vysledek1);
        
        double v = arcsin(*vysledek1);
        *vysledek = v;
        return 0;
    }

    if (strncmp(vstup + *i, "arccos", 6) == 0) {
        *i += 6;


        if (vstup[*i] != '(') return 1;
        (*i)++;

        if (nactiArgument(vstup, i, pomocna, k) == 2) return 2;

        if (vstup[*i] != ')') return 1;
        (*i)++;
        pomocna[(*k)] = '\0';

        int p = 0;
        hlavniretezec(pomocna, &p, vysledek1);
        double v = arccos(*vysledek1);
        *vysledek = v;
        return 0;
    }

    if (strncmp(vstup + *i, "arctg", 5) == 0) {
        *i += 5;


        if (vstup[*i] != '(') return 1;
        (*i)++;

        if (nactiArgument(vstup, i, pomocna, k) == 2) return 2;

        if (vstup[*i] != ')') return 1;
        (*i)++;
        pomocna[*k] = '\0';

        int p = 0;
        hlavniretezec(pomocna, &p, vysledek1);
        double v = arctg(*vysledek1);
        *vysledek = v;
        return 0;
    }

    // Zakladni goniometricke funkce
    if (strncmp(vstup + *i, "sin", 3) == 0) {
        *i += 3;

        if (vstup[*i] != '(') return 1;
        (*i)++;

        int pocet = 0;
        int chyba = nactiArgument(vstup, i, pomocna, &pocet);
        if (chyba != 0) return chyba;

        pomocna[pocet] = '\0';

        if (vstup[*i] != ')') return 1;
        (*i)++;

        int pozice = 0;
        chyba = hlavniretezec(pomocna, &pozice, vysledek1);
        if (chyba != 0) return chyba;


        *vysledek = sinus(*vysledek1);

       

        return 0;
    }

    if (strncmp(vstup + *i, "cos", 3) == 0) {
        *i += 3;

        if (vstup[*i] != '(') return 1;
        (*i)++;

        if (nactiArgument(vstup, i, pomocna, k) == 2) return 2;

        if (vstup[*i] != ')') return 1;
        (*i)++;
        pomocna[*k] = '\0';

        int p = 0;
        hlavniretezec(pomocna, &p, vysledek1);
        double v = cosinus(*vysledek1);
        *vysledek = v;
        return 0;
    }

    if (strncmp(vstup + *i, "tg", 2) == 0) {
        *i += 2;

        if (vstup[*i] != '(') return 1;
        (*i)++;

        if (nactiArgument(vstup, i, pomocna, k) == 2) return 2;

        if (vstup[*i] != ')') return 1;
        (*i)++;
        pomocna[*k] = '\0';

        int p = 0;
        hlavniretezec(pomocna, &p, vysledek1);
        double v = tangens(*vysledek1);
        *vysledek = v;
        return 0;


    }if (strncmp(vstup + *i, "sqrt", 4) == 0) {
        (*i) += 4;
        char pomoc1[100] = {};
        int k = 0;
        int k1 = 0;

        if (vstup[*i] != '(')
            return 1;

        (*i)++;



        if (nactiArgument(vstup, i, pomocna, &k) == 2) return 2;
        if (vstup[*i] != ',') return 1;
        (*i)++;
        if (nactiArgument(vstup, i, pomoc1, &k1) == 2) return 2;

        if (vstup[*i] != ')')
            return 1;

        (*i)++;
        pomocna[k] = '\0';
        pomoc1[k1] = '\0';

        int p = 0;
        double x = 0;
        double y = 0;
        hlavniretezec(pomocna, &p, &x);
        p = 0;
        hlavniretezec(pomoc1, &p, &y);
        *vysledek = odmocnina(x, y);

        return 0;
    }
   
    // Dekadicky logaritmus
    if (strncmp(vstup + *i, "logk", 4) == 0) {
        *i += 4;

        if (vstup[*i] != '(')
            return 1;

        (*i)++;
        int chyba = nactiArgument(vstup, i, pomocna, k);
        if (chyba != 0)
            return chyba;

        if (vstup[*i] != ')')
            return 1;

        (*i)++;
        pomocna[*k] = '\0';

        int p = 0;
        chyba = hlavniretezec(pomocna, &p, vysledek1);

        if (chyba != 0)
            return chyba;

        double x = *vysledek1;

        if (x <= 0)
            return 5;

        *vysledek = oj_log10(x);

        return 0;
    }

    // Logaritmus o libovolném základu: log(x,y)

    if (strncmp(vstup + *i, "logx", 4) == 0) {
        *i += 4;

        if (vstup[*i] != '(')
            return 1;

        (*i)++;

        int k = 0;
        int k1 = 0;

        char pomocna[100] = {};
        char pomoc1[100] = {};

        // Prvni argument
        if (nactiArgument(vstup, i, pomocna, &k) == 2) return 2;

        if (vstup[*i] != ',')
            return 1;

        (*i)++;

        // Druhy argument
        if (nactiArgument(vstup, i, pomoc1, &k1) == 2) return 2;

        if (vstup[*i] != ')')
            return 1;

        (*i)++;

        pomocna[k] = '\0';
        pomoc1[k1] = '\0';

        int p = 0;
        double x = 0;
        double y = 0;

        int chyba = hlavniretezec(pomocna, &p, &x);
        if (chyba != 0)
            return chyba;

        p = 0;

        chyba = hlavniretezec(pomoc1, &p, &y);
        if (chyba != 0)
            return chyba;

        *vysledek = logx(x, y);

        return 0;
    }


    if (strncmp(vstup + *i, "ln", 2) == 0) {
        *i += 2;

        if (vstup[*i] != '(')
            return 1;

        (*i)++;

        int k = 0;

        if (nactiArgument(vstup, i, pomocna, &k) == 2) return 2;

        (*i)++;
        pomocna[k] = '\0';

        int p = 0;
        double x = 0;
        int chyba = hlavniretezec(pomocna, &p, &x);
        if (chyba != 0)
            return chyba;

        if (x <= 0)
            return 5;

        *vysledek = ln(x);

        return 0;
    }
    if (strncmp(vstup + *i, "exp", 3) == 0) {
        (*i) += 3;

        if (vstup[*i] != '(')
            return 1;

        (*i)++;

        int k = 0;

        if (nactiArgument(vstup, i, pomocna, &k) == 2) return 2;

        if (vstup[*i] != ')')
            return 1;

        (*i)++;
        pomocna[k] = '\0';

        int p = 0;
        double x = 0;

        hlavniretezec(pomocna, &p, &x);

        *vysledek = exp1(x);

        return 0;
    }
    if (strncmp(vstup + *i, "f", 1) == 0) {
        (*i) += 1;

        if (vstup[*i] != '(')
            return 1;

        (*i)++;

        int k = 0;

        if (nactiArgument(vstup, i, pomocna, &k) == 2) return 2;

        if (vstup[*i] != ')')
            return 1;

        (*i)++;
        pomocna[k] = '\0';

        int p = 0;
        double x = 0;

        hlavniretezec(pomocna, &p, &x);

        *vysledek = f1(x);

        return 0;
    }  if (strncmp(vstup + *i, "ctof", 4) == 0) {
        (*i) += 4;

        if (vstup[*i] != '(')
            return 1;

        (*i)++;

        int k = 0;

        if (nactiArgument(vstup, i, pomocna, &k) == 2) return 2;

        if (vstup[*i] != ')')
            return 1;

        (*i)++;
        pomocna[k] = '\0';

        int p = 0;
        double x = 0;

        hlavniretezec(pomocna, &p, &x);

        *vysledek = ctof(x);

        return 0;
    }
    if (strncmp(vstup + *i, "kftoc", 5) == 0) {
        (*i) += 5;

        if (vstup[*i] != '(')
            return 1;

        (*i)++;

        int k = 0;

        if (nactiArgument(vstup, i, pomocna, &k) == 2) return 2;

        if (vstup[*i] != ')')
            return 1;

        (*i)++;
        pomocna[k] = '\0';

        int p = 0;
        double x = 0;

        hlavniretezec(pomocna, &p, &x);

        *vysledek = ftoc(x);

        return 0;
    }
    if (strncmp(vstup + *i, "kftok", 5) == 0) {
        

        (*i) += 5;

       

        if (vstup[*i] != '(')
            return 1;

        (*i)++;

        int k = 0;

        int chyba = nactiArgument(vstup, i, pomocna, &k);


        if (chyba != 0)
            return chyba;

        

        if (vstup[*i] != ')')
            return 1;

        (*i)++;
        pomocna[k] = '\0';

        int p = 0;
        double x = 0;

        chyba = hlavniretezec(pomocna, &p, &x);

        

        if (chyba != 0)
            return chyba;

        *vysledek = ftok(x);

        

        return 0;
    }if (strncmp(vstup + *i, "ktof", 4) == 0) {
        (*i) += 4;

        if (vstup[*i] != '(')
            return 1;

        (*i)++;

        int k = 0;

        if (nactiArgument(vstup, i, pomocna, &k) == 2) return 2;

        if (vstup[*i] != ')')
            return 1;

        (*i)++;
        pomocna[k] = '\0';

        int p = 0;
        double x = 0;

        hlavniretezec(pomocna, &p, &x);

        *vysledek = ktof(x);

        return 0;
    }if (strncmp(vstup + *i, "ctok", 4) == 0) {
        (*i) += 4;

        if (vstup[*i] != '(')
            return 1;

        (*i)++;

        int k = 0;

        if (nactiArgument(vstup, i, pomocna, &k) == 2) return 2;

        if (vstup[*i] != ')')
            return 1;

        (*i)++;
        pomocna[k] = '\0';

        int p = 0;
        double x = 0;

        hlavniretezec(pomocna, &p, &x);

        *vysledek = ctok(x);

        return 0;
    }if (strncmp(vstup + *i, "ktoc", 4) == 0) {
        (*i) += 4;

        if (vstup[*i] != '(')
            return 1;

        (*i)++;

        int k = 0;

        if (nactiArgument(vstup, i, pomocna, &k) == 2) return 2;

        if (vstup[*i] != ')')
            return 1;

        (*i)++;
        pomocna[k] = '\0';

        int p = 0;
        double x = 0;

        hlavniretezec(pomocna, &p, &x);

        *vysledek = ktoc(x);

        return 0;
    }
    if (strncmp(vstup + *i, "dtor", 4) == 0) {
        (*i) += 4;

        if (vstup[*i] != '(')
            return 1;

        (*i)++;

        int k = 0;

        if (nactiArgument(vstup, i, pomocna, &k) == 2) return 2;

        if (vstup[*i] != ')')
            return 1;

        (*i)++;
        pomocna[k] = '\0';

        int p = 0;
        double x = 0;

        hlavniretezec(pomocna, &p, &x);

        *vysledek = dtor(x);

        return 0;
    }if (strncmp(vstup + *i, "rtod", 4) == 0) {
        (*i) += 4;

        if (vstup[*i] != '(')
            return 1;

        (*i)++;

        int k = 0;


        if (nactiArgument(vstup, i, pomocna, &k) == 2) return 2;

        if (vstup[*i] != ')')
            return 1;

        (*i)++;
        pomocna[k] = '\0';

        int p = 0;
        double x = 0;

        hlavniretezec(pomocna, &p, &x);

        *vysledek = rtod(x);

        return 0;
    }



    if (strncmp(vstup + *i, "mod", 3) == 0) {
        (*i) += 3;
        char pomoc1[100] = {};
        int k = 0;
        int k1 = 0;

        if (vstup[*i] != '(')
            return 1;

        (*i)++;



        if (nactiArgument(vstup, i, pomocna, &k) == 2) return 2;
        if (vstup[*i] != ',') return 1;
        (*i)++;
        if (nactiArgument(vstup, i, pomoc1, &k1) == 2) return 2;

        if (vstup[*i] != ')')
            return 1;

        (*i)++;
        pomocna[k] = '\0';
        pomoc1[k1] = '\0';

        int p = 0;
        double x = 0;
        double y = 0;
        hlavniretezec(pomocna, &p, &x);
        hlavniretezec(pomoc1, &p, &y);
        *vysledek = mod(x, y);

        return 0;
    }// Komplexni scitani

    if (strncmp(vstup + *i, "komplexsci", 10) == 0) {

        *i += 10;

        if (vstup[*i] != '(')
            return 1;

        (*i)++;

        double a = 0, b = 0, c = 0, d = 0;

        int chyba = nactiHodnotu(&a, ',');
        if (chyba != 0) return chyba;

        chyba = nactiHodnotu(&b, ',');
        if (chyba != 0) return chyba;

        chyba = nactiHodnotu(&c, ',');
        if (chyba != 0) return chyba;

        chyba = nactiHodnotu(&d, ')');
        if (chyba != 0) return chyba;

        struct komplexni u = { a, b };
        struct komplexni v = { c, d };
        struct komplexni w = {};

        komplexnialscitani(u, v, &w);

        if (w.imag < 0)
            printf("%lf - %lfi\n", w.real, -w.imag);
        else
            printf("%lf + %lfi\n", w.real, w.imag);

        return 0;
    }


    // Komplexni nasobeni

    if (strncmp(vstup + *i, "komplnas", 8) == 0) {

        *i += 8;

        if (vstup[*i] != '(')
            return 1;

        (*i)++;

        double a = 0, b = 0, c = 0, d = 0;

        int chyba = nactiHodnotu(&a, ',');
        if (chyba != 0) return chyba;

        chyba = nactiHodnotu(&b, ',');
        if (chyba != 0) return chyba;

        chyba = nactiHodnotu(&c, ',');
        if (chyba != 0) return chyba;

        chyba = nactiHodnotu(&d, ')');
        if (chyba != 0) return chyba;

        struct komplexni u = { a, b };
        struct komplexni v = { c, d };
        struct komplexni w = {};

        komplexnialonasobeni(u, v, &w);

        if (w.imag < 0)
            printf("%lf - %lfi\n", w.real, -w.imag);
        else
            printf("%lf + %lfi\n", w.real, w.imag);

        return 0;
    }


    // Komplexni odcitani

    if (strncmp(vstup + *i, "komplmin", 8) == 0) {

        *i += 8;

        if (vstup[*i] != '(')
            return 1;

        (*i)++;

        double a = 0, b = 0, c = 0, d = 0;

        int chyba = nactiHodnotu(&a, ',');
        if (chyba != 0) return chyba;

        chyba = nactiHodnotu(&b, ',');
        if (chyba != 0) return chyba;

        chyba = nactiHodnotu(&c, ',');
        if (chyba != 0) return chyba;

        chyba = nactiHodnotu(&d, ')');
        if (chyba != 0) return chyba;

        struct komplexni u = { a, b };
        struct komplexni v = { c, d };
        struct komplexni w = {};

        komplexnialodecitani(u, v, &w);

        if (w.imag < 0)
            printf("%lf - %lfi\n", w.real, -w.imag);
        else
            printf("%lf + %lfi\n", w.real, w.imag);

        return 0;
    }


    // Komplexni deleni
    // Zatim ponechavam puvodni volani funkce z tveho kodu.

    if (strncmp(vstup + *i, "kompldel", 8) == 0) {

        *i += 8;

        if (vstup[*i] != '(')
            return 1;

        (*i)++;

        double a = 0, b = 0, c = 0, d = 0;

        int chyba = nactiHodnotu(&a, ',');
        if (chyba != 0) return chyba;

        chyba = nactiHodnotu(&b, ',');
        if (chyba != 0) return chyba;

        chyba = nactiHodnotu(&c, ',');
        if (chyba != 0) return chyba;

        chyba = nactiHodnotu(&d, ')');
        if (chyba != 0) return chyba;

        struct komplexni u = { a, b };
        struct komplexni v = { c, d };
        struct komplexni w = {};

        komplexnialodeleni(u, v, &w);

        if (w.imag < 0)
            printf("%lf - %lfi\n", w.real, -w.imag);
        else
            printf("%lf + %lfi\n", w.real, w.imag);

        return 0;
    }


    // Goniometricke scitani

    if (strncmp(vstup + *i, "komgsci", 7) == 0) {

        *i += 7;

        if (vstup[*i] != '(')
            return 1;

        (*i)++;

        double a = 0, b = 0, c = 0, d = 0;

        int chyba = nactiHodnotu(&a, ',');
        if (chyba != 0) return chyba;

        chyba = nactiHodnotu(&b, ',');
        if (chyba != 0) return chyba;

        chyba = nactiHodnotu(&c, ',');
        if (chyba != 0) return chyba;

        chyba = nactiHodnotu(&d, ')');
        if (chyba != 0) return chyba;

        struct goniometricky r = { a, b };
        struct goniometricky z = { c, d };
        struct goniometricky w = {};

        gonioscitani(r, z, &w);

        printf("|%lf|(sin%lfi + isin%lf)\n", w.r, w.phi, w.phi);

        return 0;
    }


    // Goniometricke nasobeni

    if (strncmp(vstup + *i, "komgnas", 7) == 0) {

        *i += 7;

        if (vstup[*i] != '(')
            return 1;

        (*i)++;

        double a = 0, b = 0, c = 0, d = 0;

        int chyba = nactiHodnotu(&a, ',');
        if (chyba != 0) return chyba;

        chyba = nactiHodnotu(&b, ',');
        if (chyba != 0) return chyba;

        chyba = nactiHodnotu(&c, ',');
        if (chyba != 0) return chyba;

        chyba = nactiHodnotu(&d, ')');
        if (chyba != 0) return chyba;

        struct goniometricky r = { a, b };
        struct goniometricky z = { c, d };
        struct goniometricky w = {};

        gonionasobeni(r, z, &w);

        printf("|%lf|(sin%lfi + isin%lf)\n", w.r, w.phi, w.phi);

        return 0;
    }


    // Goniometricke deleni

    if (strncmp(vstup + *i, "komgdel", 7) == 0) {

        *i += 7;

        if (vstup[*i] != '(')
            return 1;

        (*i)++;

        double a = 0, b = 0, c = 0, d = 0;

        int chyba = nactiHodnotu(&a, ',');
        if (chyba != 0) return chyba;

        chyba = nactiHodnotu(&b, ',');
        if (chyba != 0) return chyba;

        chyba = nactiHodnotu(&c, ',');
        if (chyba != 0) return chyba;

        chyba = nactiHodnotu(&d, ')');
        if (chyba != 0) return chyba;

        struct goniometricky r = { a, b };
        struct goniometricky z = { c, d };
        struct goniometricky w = {};

        goniodeleni(r, z, &w);

        printf("|%lf|(sin%lfi + isin%lf)\n", w.r, w.phi, w.phi);

        return 0;
    }


    // Goniometricke odcitani

    if (strncmp(vstup + *i, "komgmin", 7) == 0) {

        *i += 7;

        if (vstup[*i] != '(')
            return 1;

        (*i)++;

        double a = 0, b = 0, c = 0, d = 0;

        int chyba = nactiHodnotu(&a, ',');
        if (chyba != 0) return chyba;

        chyba = nactiHodnotu(&b, ',');
        if (chyba != 0) return chyba;

        chyba = nactiHodnotu(&c, ',');
        if (chyba != 0) return chyba;

        chyba = nactiHodnotu(&d, ')');
        if (chyba != 0) return chyba;

        struct goniometricky r = { a, b };
        struct goniometricky z = { c, d };
        struct goniometricky w = {};

        gonioodcitani(r, z, &w);

        printf("|%lf|(sin%lfi + isin%lf)\n", w.r, w.phi, w.phi);

        return 0;
    }


    // Prevod goniometrickeho tvaru na komplexni

    if (strncmp(vstup + *i, "goitokomp", 9) == 0) {

        *i += 9;

        if (vstup[*i] != '(')
            return 1;

        (*i)++;

        double a = 0, b = 0;

        int chyba = nactiHodnotu(&a, ',');
        if (chyba != 0) return chyba;

        chyba = nactiHodnotu(&b, ')');
        if (chyba != 0) return chyba;

        struct goniometricky r = { a, b };
        struct komplexni w = {};

        goniometrickyNaKomplexni(r, &w);

        if (w.imag < 0)
            printf("%lf - %lfi\n", w.real, -w.imag);
        else
            printf("%lf + %lfi\n", w.real, w.imag);

        return 0;
    }


    // Prevod komplexniho tvaru na goniometricky

    if (strncmp(vstup + *i, "komtogoi", 8) == 0) {

        *i += 8;

        if (vstup[*i] != '(')
            return 1;

        (*i)++;

        double a = 0, b = 0;

        int chyba = nactiHodnotu(&a, ',');
        if (chyba != 0) return chyba;

        chyba = nactiHodnotu(&b, ')');
        if (chyba != 0) return chyba;

        struct komplexni r = { a, b };

        double c = 0;
        double d = 0;

        komplexnigoniometricky(r, &c, &d);

        printf("|%lf|(cos(%lf) + i*sin(%lf))\n", c, d, d);

        return 0;
    }


    // Konstanty

    if (strncmp(vstup + *i, "pi", 2) == 0) {

        *i += 2;

        *vysledek = pi1();

        return 0;
    }

    if (vstup[*i] == 'e') {

        (*i)++;

        *vysledek = e1();

        return 0;
    }

    return 3;
};
 
double vypocet(double* r, char* o, int pocet) {

    if (pocet < 0)
        return NAN1;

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
        }
        else {
            if (r[i + 1] == 0)
                return NAN1;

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
        }
        else if (o[i] == '-') {
            vysledek -= r[i + 1];
        }
        else {
            return NAN1;
        }
    }

    return vysledek;
}

int vysledekkvd(char* vstup, double v[4]) {
    char pomocna[100] = {};
    int l = 0;
    int* i = &l;

    int k = 0;
    int k1 = 0;
    int k2 = 0;

    char pomoc1[100] = {};
    char pomoc2[100] = {};

    if (strncmp(vstup + *i, "kvd", 3) == 0) {
        (*i) += 3;

        if (vstup[*i] != '(')
            return 1;

        (*i)++;

        // Prvni argument
        if (nactiArgument(vstup, i, pomocna, &k) == 2)
            return 2;

        if (vstup[*i] != ',')
            return 1;

        (*i)++;

        // Druhy argument
        if (nactiArgument(vstup, i, pomoc1, &k1) == 2)
            return 2;

        if (vstup[*i] != ',')
            return 1;

        (*i)++;

        // Treti argument
        if (nactiArgument(vstup, i, pomoc2, &k2) == 2)
            return 2;

        if (vstup[*i] != ')')
            return 1;

        (*i)++;

        pomocna[k] = '\0';
        pomoc1[k1] = '\0';
        pomoc2[k2] = '\0';

        double x = 0;
        double y = 0;
        double z = 0;

        int p = 0;

        int chyba = hlavniretezec(pomocna, &p, &x);
        if (chyba != 0)
            return chyba;

        p = 0;
        chyba = hlavniretezec(pomoc1, &p, &y);
        if (chyba != 0)
            return chyba;

        p = 0;
        chyba = hlavniretezec(pomoc2, &p, &z);
        if (chyba != 0)
            return chyba;

        double xi = kvadratickarovnice(x, y, z);

        // Jeden koren
        if (xi == 0) {
            v[0] = *x1;
            v[1] = 0;
            v[2] = 0;
            v[3] = 0;

            printf("%lf\n", *x1);
        }

        // Dva realne koreny
        else if (xi == 1) {
            v[0] = *x1;
            v[1] = 0;
            v[2] = *x2;
            v[3] = 0;

            printf("%lf\n", *x1);
            printf("%lf\n", *x2);
        }

        // Dva komplexni koreny
        else if (xi == 2) {
            v[0] = *x1;
            v[1] = *x2;
            v[2] = *x1;
            v[3] = -*x2;

            printf("%lf + %lf i\n", *x1, *x2);
            printf("%lf - %lf i\n", *x1, *x2);
        }

        return 0;
    
    }

    return 1;
}
