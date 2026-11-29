#include "include/history.h" //zapis1()
#include "include/input.hpp" //vstup1(),pamet_nastav_posledni()
#include "include/parser.h"  //hlavniretezec()
#include "include/pomoctparser.h"
#include <algorithm>
#include <cctype>
#include <fmt/color.h>
#include <map>
#include <stdio.h>
#include <stdlib.h>

#define INF(x) fmt::print(fmt::fg(fmt::color::green), "OK: {}\n", x)
#define ERR(x) fmt::print(fmt::fg(fmt::color::red), "ERR: {}\n", x)
using namespace std;

int main()
{
        // char  *vstup = nullptr; // pomocni ukazatel, kdyby z inputu nic
        // neprislo
        double  a = 0; // pomocna promena pro inicializaci vysledku
        double *vysledek = &a;
        double  v[4] = {}; // pole pro kvd
        int     i = 0; // pomocna promena (souradnice v poly vstupniho stringu)
        i_pamet mem;
        mem.memory = std::map<std::string, double>();

        printf("\n");
        printf("====================================================\n");
        printf("             VEDECKA KALKULACKA - NAPOVEDA\n");
        printf("====================================================\n");
        printf(" POZN: Veskere uhly se zadavaji v RAD, pro jine jednotky "
               "pouzijte dtor(d)\n");
        printf("Napr: sin(dtor(180))\n");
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
        printf("====================================================\n");
        printf("                SYSTEMOVE PRIKAZY                   \n");
        printf(" - Vzdy zacinaji znakem ';' a nasleduje jmeno prikazu\n");
        printf(";q                                 - vypne se program\n");
        printf("================\nPAMET:\n");
        printf("Posledni vypocet je vzdy ulozen v promenne ANS \n");
        printf(";set <A> <B>                       - nastavi hodnotu pr. A na "
               "hodnotu B  \n");
        printf(" PRIKLAD: \n");
        printf("ANS+12+3 \n");
        printf("====================================================\n");
        printf("              KONEC NAPOVEDY\n");
        printf("====================================================\n\n");

        // main.cpp
        while (auto radek = get_user_input()) {
                if (radek->empty())
                        continue;
                if (radek->starts_with(";")) {
                        radek->erase(0, 1);
                        if (radek->starts_with("q"))
                                break;
                        if (radek->starts_with("set ")) {
                                radek->erase(0, 4);
                                auto pos = radek->find(' ');
                                if (pos == std::string::npos) {
                                        ERR("Missing arguments for set");
                                        continue;
                                }
                                auto res =
                                    set_mem_named(mem, radek->substr(0, pos),
                                                  radek->substr(pos + 1));
                                if (!res) {
                                        ERR("Command failed: " + res.error());
                                        continue;
                                }
                                INF(res->c_str());
                                continue;
                        } else {
                                ERR(std::string("Unknown command: ") +
                                    radek->data());
                                continue;
                        }
                }
                auto vstup = i_walk_input_emplace_vars(mem, *radek);
                if (!vstup) {
                        ERR(vstup.error());
                        continue;
                }
                if (!is_input_valid(*vstup)) {
                        ERR("Invalid character or input too long");
                        continue;
                }
                strip_spaces(&(*vstup));

                if (vstup->starts_with("kvd")) {
                        int chyba = vysledekkvd(vstup->data(), v);
                        if (chyba != 0) {
                                ERR(std::string("Parser has failed with error "
                                                "number:") +
                                    std::to_string(chyba));
                                continue;
                        } else
                                zapisKVD(radek->data(), v);
                } else {
                        int chyba = hlavniretezec(vstup->data(), &i, vysledek);
                        if (chyba == 0) {
                                uloz_historii(radek->data(), vysledek);
                                pamet_nastav_posledni(mem, *vysledek);
                                printf("= %lf\n", *vysledek);
                        } else
                                ERR(std::string("Parser has failed with error "
                                                "number: ") +
                                    std::to_string(chyba));
                }
        }
}
