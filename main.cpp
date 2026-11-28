#include <iostream>//strncmp(),strlen()
#include "parser.h"//hlavniretezec() 
#include "pomoctparser.h"//kvd()
#include "input.h"//vstup1(),pamet_nastav_posledni()
#include "history.h"//zapis1()

using namespace std;

int main() {
    char* vstup = nullptr;//pomocni ukazatel, kdyby z inputu nic neprislo
    double a = 0; //pomocna promena pro inicializaci vysledku 
    double* vysledek = &a;
    double v[4] = {};//pole pro kvd
    int i = 0; //pomocna promena (souradnice v poly vstupniho stringu)
    

        printf("\n");
        printf("====================================================\n");
        printf("             VEDECKA KALKULACKA - NAPOVEDA\n");
        printf("====================================================\n");

        printf("\n");
        printf(" ARITMETIKA\n");
        printf("----------------------------------------------------\n");
        printf("  5+3                 Scitani\n");
        printf("  5-3                 Odcitani\n");
        printf("  5*3                 Nasobeni\n");
        printf("  5/3                 Deleni\n");
        printf("  5^3                 Mocnina\n");
        printf("  mod(10,3)           Zbytek po deleni\n");
        printf("  f()                 faktorial\n");

        printf("\n");
        printf(" MOCNINY A ODMOCNINY\n");
        printf("----------------------------------------------------\n");
        printf("  sqr(25,2)           Odmocnina (25 na 2. odmocninu)\n");
        printf("  exp(2)              Exponencialni funkce e^x\n");

        printf("\n");
        printf(" LOGARITMY\n");
        printf("----------------------------------------------------\n");
        printf("  log10(100)          Dekadicky logaritmus\n");
        printf("  logx(2,8)           Logaritmus o zakladu 2 z 8\n");
        printf("  ln(10)              Prirozeny logaritmus\n");

        printf("\n");
        printf(" GONIOMETRICKE FUNKCE\n");
        printf("----------------------------------------------------\n");
        printf("  sin(30)             Sinus\n");
        printf("  cos(60)             Kosinus\n");
        printf("  tg(45)              Tangens\n");
        printf("  arcsin(0.5)         Inverzni sinus\n");
        printf("  arccos(0.5)         Inverzni kosinus\n");
        printf("  arctg(1)            Inverzni tangens\n");

        printf("\n");
        printf(" PREVODY JEDNOTEK\n");
        printf("----------------------------------------------------\n");
        printf("  ctof(25)            Celsia na Fahrenheity\n");
        printf("  ftoc(77)            Fahrenheity na Celsia\n");
        printf("  ftok(32)            Fahrenheity na Kelviny\n");
        printf("  ktof(300)           Kelviny na Fahrenheity\n");
        printf("  ctok(25)            Celsia na Kelviny\n");
        printf("  ktoc(300)           Kelviny na Celsia\n");
        printf("  dtor(180)           Stupne na radiany\n");
        printf("  rtod(3.14)          Radiany na stupne\n");

        printf("\n");
        printf(" KOMPLEXNI CISLA\n");
        printf("----------------------------------------------------\n");
        printf("  komplexsci(a,b,c,d) Scitani komplexnich cisel\n");
        printf("  komplmin(a,b,c,d)   Odcitani komplexnich cisel\n");
        printf("  komplnas(a,b,c,d)   Nasobeni komplexnich cisel\n");
        printf("  kompldel(a,b,c,d)   Deleni komplexnich cisel\n");
        printf("\n");
        printf("  Format argumentu:\n");
        printf("  (real1,imag1,real2,imag2)\n");
        printf("\n");
        printf("  Priklad:\n");
        printf("  komplexsci(2,3,4,5)\n");
        printf("  (2+3i) + (4+5i)\n");

        printf("\n");
        printf(" GONIOMETRICKY TVAR KOMPLEXNIHO CISLA\n");
        printf("----------------------------------------------------\n");
        printf("  komtogoi(a,b)       Komplexni -> goniometricky tvar\n");
        printf("  goitokomp(r,phi)    Goniometricky -> komplexni tvar\n");
        printf("\n");
        printf("  Format komtogoi:\n");
        printf("  komtogoi(real,imag)\n");
        printf("\n");
        printf("  Format goitokomp:\n");
        printf("  goitokomp(modul,argument)\n");
        printf("\n");
        printf("  Priklad:\n");
        printf("  komtogoi(10,10)\n");
        printf("  goitokomp(14.142136,0.785398)\n");

        printf("\n");
        printf(" OPERACE V GONIOMETRICKEM TVARU\n");
        printf("----------------------------------------------------\n");
        printf("  komgsci(a,b,c,d)    Scitani\n");
        printf("  komgmin(a,b,c,d)    Odcitani\n");
        printf("  komgnas(a,b,c,d)    Nasobeni\n");
        printf("  komgdel(a,b,c,d)    Deleni\n");
        printf("\n");
        printf("  Format argumentu:\n");
        printf("  (modul1,phi1,modul2,phi2)\n");

        printf("\n");
        printf(" KVADRATICKE ROVNICE\n");
        printf("----------------------------------------------------\n");
        printf("  kvd(a,b,c)          Reseni kvadraticke rovnice\n");
        printf("\n");
        printf("  Rovnice:\n");
        printf("  ax^2 + bx + c = 0\n");
        printf("\n");
        printf("  Priklad:\n");
        printf("  kvd(1,5,6)\n");

        printf("\n");
        printf(" KONSTANTY\n");
        printf("----------------------------------------------------\n");
        printf("  pi                  Cislo PI\n");
        printf("  e                   Eulerovo cislo\n");

        printf("\n");
        printf(" DALSÍ INFORMACE\n");
        printf("----------------------------------------------------\n");
        printf("  Funkce lze vnorovat do sebe.\n");
        printf("  Priklad: sin(pi*(10+5))\n");
        printf("  Lze pouzivat desetinna i zaporna cisla.\n");
        printf("  Priklad: -5.25+10\n");
        printf("\n");
        printf(" PAMET:\n");
        printf("   a       - nacteni hodnoty z pameti A\n");
        printf("   b       - nacteni hodnoty z pameti B\n");
        printf("   c       - nacteni hodnoty z pameti C\n");
        printf("   a =     - ulozeni vysledku do pameti A\n");
        printf("   b =     - ulozeni vysledku do pameti B\n");
        printf("   c =     - ulozeni vysledku do pameti C\n");
        printf("\n");
        printf(" Priklad:\n");
        printf("   10+5    - vypocita 15\n");
        printf("   a       - nacte hodnotu ulozenou v pameti A\n");
        printf("   a+10    - pouzije hodnotu z pameti A ve vypoctu\n");
        printf("\n");
        printf("   q       - vypne se program\n");
        printf("====================================================\n");
        printf("              KONEC NAPOVEDY\n");
        printf("====================================================\n\n");
    



    while (true) {

        vstup = vstup1(); //vola funkci pro vstup a adresu vstupu

        if (vstup == nullptr)// kontroluje ze funkce vstup1 vratila platni ukazatel(typicky nastane tato podminka kdyz operacni system neprizadi pamet)
            break;

        if (strcmp(vstup, "q") == 0) { //kdyz uzivatel zmackne q ukonci se hlavni cyklus coz ukonci program
            free(vstup);
            break;
        }

        if (strlen(vstup) == 0) { //kontroluje jestli uzivatel neco zadal
            free(vstup);
            continue;
        }

        

        if (strncmp(vstup, "kvd", 3) == 0) {

            int chyba = vysledekkvd(vstup, v);

            if (chyba != 0) {
                printf("Chyba parseru: %d\n", chyba);
            }
            else {
                zapisKVD(vstup, v);
            }
        }
        else {

            int chyba = hlavniretezec(vstup, &i, vysledek); //vola vstupni funkci pro parser a ta vraci budto 0 (vse ok)nebo jine cislo (neco se pokazilo) 

            if (chyba == 0) {
                zapis(vstup, vysledek);//vola se funkce zapis ktera zapisuje do historie
                pamet_nastav_posledni(vstup, *vysledek);

                printf("=%lf\n", *vysledek);//vypise vysledek krome kvadraticke rovnice 
            }
            else {
                printf("Chyba parseru: %d\n", chyba);//vypise o jakou chybu jde ciste pro debugging
            }
        }

    }

   

        free(vstup);
    }


}

