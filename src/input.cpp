#include "include/mathcore.h"
#include <iostream>

char *vstup1()
{
        pi1();

        int   znak;
        int   hodnota1 = 0;
        int   hodnota = 0;
        char *pomocny;

        int  *rad_variable = &hodnota1;

        printf("\n========== VEDECKA KALKULACKA ==========\n"
               "\n"
               " ARITMETIKA:\n"
               "   5+3   5-3   5*3   5/3\n"
               "   mod(5,3)   abs(-5)   fmod(5.5,2)\n"
               "\n"
               " MOCNINY A ODMOCNINY:\n"
               "   celomocneni(2,3)   mocnina(2,3)\n"
               "   odmocnina(8,3)\n"
               "\n"
               " LOGARITMY A EXPONENCIALNI FUNKCE:\n"
               "   ln(5)   Log10(100)   logx(8,2)   exp1(2)\n"
               "\n"
               " GONIOMETRIE:\n"
               "   sinus(30)   cosinus(60)   tangens(45)\n"
               "   arcsin(0.5)   arccos(0.5)   arctg(1)\n"
               "\n"
               " KVADRATICKE ROVNICE:\n"
               "   kvadratickarovnice(1,-3,2)\n"
               "\n"
               " KOMPLEXNI CISLA:\n"
               "   komplexnialscitani((2,3),(4,5))\n"
               "   komplexnialodecitani((2,3),(4,5))\n"
               "   komplexnialonasobeni((2,3),(4,5))\n"
               "   komplexnialodeleni((2,3),(4,5))\n"
               "   komplexnigoniometricky((3,4))\n"
               "   goniometrickyNaKomplexni((5,0.93))\n"
               "\n"
               " PREVODY UHLU:\n"
               "   dtor(180)   rtod(3.14159)\n"
               "\n"
               " PREVODY TEPLOT:\n"
               "   ctof(25)   ftoc(77)   ftok(77)\n"
               "   ktof(300)   ctok(25)   ktoc(300)\n"
               "\n"
               "=======================================\n");

        // Výběr radiánů nebo stupňů
        printf("Radiany (1) nebo stupne (2), Enter = bez nastaveni: ");

        znak = getchar();

        if (znak == '\n' || znak == EOF) {
                *rad_variable = 0;
        } else {
                ungetc(znak, stdin);

                while (true) {
                        if (scanf("%d", rad_variable) != 1) {
                                *rad_variable = 0;
                        }

                        while ((znak = getchar()) != '\n' && znak != EOF) {
                        }

                        if (*rad_variable >= 0 && *rad_variable <= 2) {
                                break;
                        }

                        printf("Zadej 1, 2 nebo Enter: ");
                }
        }

        // Alokace paměti pro výraz
        int   k = 1;
        char *text = (char *)malloc(k * sizeof(char));

        if (text == nullptr) {
                return nullptr;
        }

        printf("Dej mi neco: ");

        // Načítání výrazu
        while ((znak = getchar()) != '\n' && znak != EOF) {

                if (znak == '\b' || znak == 127) {
                        if (hodnota > 0) {
                                hodnota--;
                        }
                } else {
                        pomocny =
                            (char *)realloc(text, (hodnota + 2) * sizeof(char));

                        if (pomocny == nullptr) {
                                free(text);
                                printf("Moc dlouhy vstup");
                                return nullptr;
                        }

                        text = pomocny;
                        text[hodnota] = (char)znak;
                        hodnota++;
                }
        }

        text[hodnota] = '\0';

        return text;
}
