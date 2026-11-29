#pragma once

// Konstanty
extern double  nula;
extern double  NAN1;
extern double  x1hodnota;
extern double  x2hodnota;
extern double *x1;
extern double *x2;
extern double  nula1;
extern double *PI;
extern double *e;
struct komplexni{//definujeme strukturu pro komplexni cisla
	double real;
	double imag;
};


// Základní matematické funkce
int    mod(int a, int b);
double abs1(double a);
double fmod1(double a, double b);
double celomocneni(double a, int b);
double ln(double a);
double exp1(double x);
double f1(int b);
double e1();
double mocnina(double a, double b);
double pi1();
double log10(double a);
double logx(double a, double b);
double oj_log10(double a);

// Aritmetické operace
double plus(double a, double b);
double minus(double a, double b);
double krat(double a, double b);
double deleno(double a, double b);

// Goniometrické funkce
double sinus(double a);
double cosinus(double a);
double tangens(double a);
double odmocnina(double a, double b);
double arctg(double a);
double arcsin(double x);
double arccos(double x);

// Kvadratická rovnice
double kvadratickarovnice(double a, double b, double c);

// Převody teplot
double ctof(double a);
double ftoc(double a);
double ftok(double a);
double ktof(double a);
double ctok(double a);
double ktoc(double a);

// Komplexní čísla
void komplexnialscitani(struct komplexni u, struct komplexni v,
                        struct komplexni *w);
void komplexnialodecitani(struct komplexni u, struct komplexni v,
                          struct komplexni *w);
void komplexnialonasobeni(struct komplexni u, struct komplexni v,
                          struct komplexni *w);
void komplexnialodeleni(struct komplexni u, struct komplexni v,
                        struct komplexni *w);

// Goniometrický tvar komplexních čísel
struct goniometricky {
        double r;
        double phi;
};

void komplexnigoniometricky(struct komplexni z, double *r, double *phi);
void goniometrickyNaKomplexni(struct goniometricky z, struct komplexni *w);

void gonioscitani(struct goniometricky u, struct goniometricky v,
                  struct goniometricky *w);
void gonioodcitani(struct goniometricky u, struct goniometricky v,
                   struct goniometricky *w);
void gonionasobeni(struct goniometricky u, struct goniometricky v,
                   struct goniometricky *w);
void goniodeleni(struct goniometricky u, struct goniometricky v,
                 struct goniometricky *w);

// Převody úhlů
double dtor(double a);
double rtod(double a);
