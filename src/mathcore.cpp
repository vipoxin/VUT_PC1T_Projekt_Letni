// funkcematematicke.cpp: Definuje vstupní bod pro aplikaci.
//

#include "stdio.h"//zakldni funkce
struct komplexni {//definujeme strukturu pro komplexni cisla
	double real;
	double imag;
};
double nula = 0.0;
double NAN1 = nula / nula;//definujeme si vlastni NaN
double x1hodnota = 0;
double x2hodnota = 0;
double* x1 = &x1hodnota;
double* x2 = &x2hodnota;

double nula1 = 0.0;

double* pi = &nula;//vytvarime pointer pro pi
double* e = &nula1;//vytvarime pointer pro pi



int mod(int a, int b) { //funkce mod
	if (b <= 0) return 0;

	while (a < 0) {
		a += b;
	}

	while (a >= b) {
		a -= b;
	}

	return a;
}
double abs1(double a) {//funkce absolutni hodnota
	if (a < 0) {
		return -a;
	}
	return a;
}
double fmod1(double a, double b) {//funkce modula ale pro realna cisla 
	if (b <= 0) return 0;

	while (a < 0) {
		a += b;
	}

	while (a >= b) {
		a -= b;
	}

	return a;
}
double celomocneni(double a, int b) {//potrebujeme prvne nadefinovat celociselne mocneni
	double v = 1;

	if (a == 0 && b < 0) return 0;
	if (a == 0 && b == 0) return 1;

	int exponent = b;

	if (b < 0) exponent = -b;

	for (int i = 0; i < exponent; i++) {
		v *= a;
	}

	if (b < 0) {
		v = 1.0 / v;
	}

	return v;
}
double ln(double a) {//prirozeni logaritmus 
	if (a <= 0) return NAN1;

	const double LN2 = 0.6931471805599453; // konstanta pro zlepseni ln(2)
	double k = 0;

	while (a > 1.5) {
		a /= 2;
		k++;
	}

	while (a < 0.75) {
		a *= 2;
		k--;
	}

	double z = (a - 1) / (a + 1);
	double v = 0;
	double clen = z;

	for (int i = 0; i < 100; i++) {
		v += clen / (2 * i + 1);
		clen *= z * z;
	}

	return 2 * v + k * LN2;
}
double exp1(double x) {//exponcionalni funkce
	if (x < 0) {
		return 1 / exp1(-x);
	}

	double v = 0;
	double clen = 1;

	for (int i = 0; i < 60; i++) {
		v += clen;
		clen *= x / (i + 1);
	}

	return v;
}
double f1(int b) {//faktorial
	if (b >= 0) {

		double v = 1;

		for (int i = 1; i <= b; i++) {
			v *= i;
		}

		return v;
	}return NAN1;
}



double e1() {//eulorovo cislo
	double v = 1;
	for (int i = 1;i <= 100;i++) {
		v += 1.0 / f1(i);
	}
	return v;

}

double mocnina(double a, double b) {//obecne mocneni
	if (a > 0) {
		return exp1(b * ln(a));
	}

	if (a < 0 && b == (int)b) {
		return celomocneni(a, (int)b);
	}

	if (a == 0 && b > 0) {
		return 0;
	}

	if (a == 0 && b == 0) {
		return 1;
	}
	return NAN1;
}





double pi1() {//pi
	double a = 0;
	double b = 0;

	for (int i = 0; i < 100; i++) {
		double znamenko = (i % 2 == 0) ? 1.0 : -1.0;

		a += znamenko /
			((2 * i + 1) * celomocneni(5, 2 * i + 1));

		b += znamenko /
			((2 * i + 1) * celomocneni(239, 2 * i + 1));
	}

	*pi= 16 * a - 4 * b;
	return *pi;
}
double oj_log10(double a) {//log10
	if (a > 0) {
		double v = ln(a) / ln(10);
		return v;
	}return NAN1;
}
double logx(double a, double b) {
	if (a > 0 && a != 1 && b > 0) {
		return ln(b) / ln(a);
	}
	return NAN1;
}
double plus(double a, double b)//plus
{
	return a + b;
}
double minus(double a, double b)//minus
{
	return a - b;
}
double krat(double a, double b) {//krat 

	return a * b;
}
double deleno(double a, double b) {//deleno

	if (b != 0) {
		return a / b;
	}
	else return NAN1;


}
double sinus(double a) {
	a = fmod1(a, 2 * (*pi));

	double v = 0;
	double clen = a;

	for (int i = 0; i < 16; i++) {
		v += clen;
		clen *= -a * a / ((2 * i + 2) * (2 * i + 3));
	}
	if (abs1(v) < 1e-10) return 0.0;
	return v;
}double cosinus(double a) {
	a = fmod1(a, 2 * (*pi));

	if (a > *pi) a -= 2 * (*pi);
	if (a < -*pi) a += 2 * (*pi);

	double v = 0;
	double clen = 1;

	for (int i = 0; i < 16; i++) {
		v += clen;
		clen *= -a * a / ((2 * i + 1) * (2 * i + 2));
	}
	if (abs1(v) < 1e-10) return 0.0;

	return v;
}
double tangens(double a) {
	double c = sinus(a);
	double d = cosinus(a);

	if (abs1(d) < 1e-10) {
		return NAN1;
	}

	if (abs1(c) < 1e-10) {
		return 0.0;
	}

	return c / d;
}
double odmocnina(double a, double b) {
	if (b <= 0 || b != (int)b)
		return NAN1;

	if (a == 0)
		return 0;

	if (a < 0) {
		if ((int)b % 2 == 0)
			return NAN1;

		return -odmocnina(-a, b);
	}

	double x = a;

	for (int i = 0; i < 100; i++) {
		x = (1.0 / b) *
			((x * (b - 1)) + (a / celomocneni(x, b - 1)));
	}

	return x;
}
double arctg(double a) {
	double vysledek = 0;
	double znamenko = 1;

	if (a > 1) {
		a = 1 / a;
		znamenko = -1;
		vysledek = (*pi) / 2;
	}
	else if (a < -1) {
		a = 1 / a;
		znamenko = -1;
		vysledek = -(*pi) / 2;
	}

	double u = a / (1 + odmocnina(1 + mocnina(a, 2), 2));
	double v = 0;
	double clen = u;

	for (int i = 0; i < 100; i++) {
		v += mocnina(-1, i) * clen / (2 * i + 1);
		clen *= u * u;
	}

	return vysledek + znamenko * 2 * v;
}
double arcsin(double x) {
	if (x == 1) return (*pi) / 2;
	if (x == -1) return -(*pi) / 2;
	if (abs1(x) > 1) return NAN1; // chyba
	return arctg(x / odmocnina(1 - mocnina(x, 2), 2));
}
double arccos(double x) {
	if (abs1(x) > 1) return NAN1; // chyba
	return (*pi) / 2 - arcsin(x);
}


double kvadratickarovnice(double a, double b, double c) {

	if (a == 0) {
		return -1; // Není kvadratická rovnice
	}

	double D = mocnina(b, 2) - (4 * a * c);

	// Ošetření nepřesnosti výpočtu diskriminantu
	double tolerance = 1e-12 * (b * b + abs1(4 * a * c));

	if (abs1(D) <= tolerance) {
		D = 0;
	}

	if (D > 0) {
		*x1 = (-b + odmocnina(D, 2)) / (2 * a);
		*x2 = (-b - odmocnina(D, 2)) / (2 * a);
		return 1;
	}

	if (D == 0) {
		*x1 = -b / (2 * a);
		*x2 = *x1;
		return 0;
	}

	if (D < 0) {
		*x1 = -b / (2 * a);
		*x2 = odmocnina(abs1(D), 2) / abs1(2 * a);
		return 2;
	}

	return -1;
}

double ctof(double a) {//celsius to fehreint
	return (9.0 / 5.0) * a + 32;
}

double ftoc(double a) {
	return (5.0 / 9.0) * (a - 32);//fehreint to celsius
}

double ftok(double a) {
	return (5.0 / 9.0) * (a + 459.67);//fehreint to kelvin
}

double ktof(double a) {
	return (9.0 / 5.0) * (a - 273.15) + 32;
}

double ctok(double a) {//celsius to kelvin
	return a + 273.15;
}

double ktoc(double a) {//kelvin to celsius
	return a - 273.15;
}
void komplexnialscitani(struct komplexni u, struct komplexni v, struct komplexni* w) {//soucest komplexniho cisla v algebraickem tvaru
	w->real = u.real + v.real;
	w->imag = u.imag + v.imag;
}

void komplexnialodecitani(struct komplexni u, struct komplexni v, struct komplexni* w) {//odecitani komplexniho cisla v algebraickem tvaru
	w->real = u.real - v.real;
	w->imag = u.imag - v.imag;
}

void komplexnialonasobeni(struct komplexni u, struct komplexni v, struct komplexni* w) {//soucin komplexniho cisla v algebraickem tvaru
	w->real = (u.real * v.real) - (u.imag * v.imag);
	w->imag = (u.real * v.imag) + (u.imag * v.real);
}

void komplexnialodeleni(struct komplexni u, struct komplexni v, struct komplexni* w) {//deleni komplexniho cisla v algebraickem tvaru
	double jmenovatel = (v.real * v.real) + (v.imag * v.imag);

	if (jmenovatel != 0) {
		w->real = ((u.real * v.real) + (u.imag * v.imag)) / jmenovatel;
		w->imag = ((u.imag * v.real) - (u.real * v.imag)) / jmenovatel;
	}
	else {
		w->real = NAN1;
		w->imag = NAN1;
	}
}

struct goniometricky {
	double r;
	double phi;
};

// Prevod algebraickeho tvaru na goniometricky
void komplexnigoniometricky(struct komplexni z, double* r, double* phi)
{
	*r = odmocnina(z.real * z.real + z.imag * z.imag, 2);

	if (z.real > 0) {
		*phi = arctg(z.imag / z.real);
	}
	else if (z.real < 0 && z.imag >= 0) {
		*phi = arctg(z.imag / z.real) + *pi;
	}
	else if (z.real < 0 && z.imag < 0) {
		*phi = arctg(z.imag / z.real) - *pi;
	}
	else if (z.real == 0 && z.imag > 0) {
		*phi = *pi / 2;
	}
	else if (z.real == 0 && z.imag < 0) {
		*phi = -*pi / 2;
	}
	else {
		*phi = 0; // Argument nuly neni definovany.
	}
}

// Prevod goniometrickeho tvaru na algebraicky
void goniometrickyNaKomplexni(struct goniometricky z, struct komplexni* w)
{
	w->real = z.r * cosinus(z.phi);
	w->imag = z.r * sinus(z.phi);
}


void gonioscitani(struct goniometricky u,//scitani komplexni cisel v goniometricke tvaru 
	struct goniometricky v,
	struct goniometricky* w)
{
	struct komplexni a, b, c;

	goniometrickyNaKomplexni(u, &a);
	goniometrickyNaKomplexni(v, &b);

	komplexnialscitani(a, b, &c);

	komplexnigoniometricky(c, &w->r, &w->phi);
}


void gonioodcitani(struct goniometricky u, //odecitani komplexni cisel v goniometricke tvaru 
	struct goniometricky v,
	struct goniometricky* w)
{
	struct komplexni a, b, c;

	goniometrickyNaKomplexni(u, &a);
	goniometrickyNaKomplexni(v, &b);

	komplexnialodecitani(a, b, &c);

	komplexnigoniometricky(c, &w->r, &w->phi);
}


void gonionasobeni(struct goniometricky u,//nasobeni komplexni cisel v goniometricke tvaru 
	struct goniometricky v,
	struct goniometricky* w)
{
	w->r = u.r * v.r;
	w->phi = u.phi + v.phi;
}


void goniodeleni(struct goniometricky u, //deleni komplexni cisel v goniometricke tvaru 
	struct goniometricky v,
	struct goniometricky* w)
{
	if (v.r == 0) return;

	w->r = u.r / v.r;
	w->phi = u.phi - v.phi;
}
double dtor(double a) {//stupnu to radiany
	double v = 0;

	v = (*pi / 180) * a;
	return v;

}
double rtod(double a) {//radiany to stupne
	double v = 0;

	v = (180 / *pi) * a;
	return v;

}// funkcematematicke.cpp: Definuje vstupní bod pro aplikaci.
//

#include "stdio.h"//zakldni funkce
struct komplexni {//definujeme strukturu pro komplexni cisla
	double real;
	double imag;
};
double nula = 0.0;
double NAN1 = nula / nula;//definujeme si vlastni NaN
double x1hodnota = 0;
double x2hodnota = 0;
double* x1 = &x1hodnota;
double* x2 = &x2hodnota;

double nula1 = 0.0;

double* pi = &nula;//vytvarime pointer pro pi
double* e = &nula1;//vytvarime pointer pro pi



int mod(int a, int b) { //funkce mod
	if (b <= 0) return 0;

	while (a < 0) {
		a += b;
	}

	while (a >= b) {
		a -= b;
	}

	return a;
}
double abs1(double a) {//funkce absolutni hodnota
	if (a < 0) {
		return -a;
	}
	return a;
}
double fmod1(double a, double b) {//funkce modula ale pro realna cisla 
	if (b <= 0) return 0;

	while (a < 0) {
		a += b;
	}

	while (a >= b) {
		a -= b;
	}

	return a;
}
double celomocneni(double a, int b) {//potrebujeme prvne nadefinovat celociselne mocneni
	double v = 1;

	if (a == 0 && b < 0) return 0;
	if (a == 0 && b == 0) return 1;

	int exponent = b;

	if (b < 0) exponent = -b;

	for (int i = 0; i < exponent; i++) {
		v *= a;
	}

	if (b < 0) {
		v = 1.0 / v;
	}

	return v;
}
double ln(double a) {//prirozeni logaritmus 
	if (a <= 0) return NAN1;

	const double LN2 = 0.6931471805599453; // konstanta pro zlepseni ln(2)
	double k = 0;

	while (a > 1.5) {
		a /= 2;
		k++;
	}

	while (a < 0.75) {
		a *= 2;
		k--;
	}

	double z = (a - 1) / (a + 1);
	double v = 0;
	double clen = z;

	for (int i = 0; i < 100; i++) {
		v += clen / (2 * i + 1);
		clen *= z * z;
	}

	return 2 * v + k * LN2;
}
double exp1(double x) {//exponcionalni funkce
	if (x < 0) {
		return 1 / exp1(-x);
	}

	double v = 0;
	double clen = 1;

	for (int i = 0; i < 60; i++) {
		v += clen;
		clen *= x / (i + 1);
	}

	return v;
}
double f1(int b) {//faktorial
	if (b >= 0) {

		double v = 1;

		for (int i = 1; i <= b; i++) {
			v *= i;
		}

		return v;
	}return NAN1;
}



double e1() {//eulorovo cislo
	double v = 1;
	for (int i = 1;i <= 100;i++) {
		v += 1.0 / f1(i);
	}
	return v;

}

double mocnina(double a, double b) {//obecne mocneni
	if (a > 0) {
		return exp1(b * ln(a));
	}

	if (a < 0 && b == (int)b) {
		return celomocneni(a, (int)b);
	}

	if (a == 0 && b > 0) {
		return 0;
	}

	if (a == 0 && b == 0) {
		return 1;
	}
	return NAN1;
}





double pi1() {//pi
	double a = 0;
	double b = 0;

	for (int i = 0; i < 100; i++) {
		double znamenko = (i % 2 == 0) ? 1.0 : -1.0;

		a += znamenko /
			((2 * i + 1) * celomocneni(5, 2 * i + 1));

		b += znamenko /
			((2 * i + 1) * celomocneni(239, 2 * i + 1));
	}

	*pi= 16 * a - 4 * b;
	return *pi;
}
double oj_log10(double a) {//log10
	if (a > 0) {
		double v = ln(a) / ln(10);
		return v;
	}return NAN1;
}
double logx(double a, double b) {
	if (a > 0 && a != 1 && b > 0) {
		return ln(b) / ln(a);
	}
	return NAN1;
}
double plus(double a, double b)//plus
{
	return a + b;
}
double minus(double a, double b)//minus
{
	return a - b;
}
double krat(double a, double b) {//krat 

	return a * b;
}
double deleno(double a, double b) {//deleno

	if (b != 0) {
		return a / b;
	}
	else return NAN1;


}
double sinus(double a) {
	a = fmod1(a, 2 * (*pi));

	double v = 0;
	double clen = a;

	for (int i = 0; i < 16; i++) {
		v += clen;
		clen *= -a * a / ((2 * i + 2) * (2 * i + 3));
	}
	if (abs1(v) < 1e-10) return 0.0;
	return v;
}double cosinus(double a) {
	a = fmod1(a, 2 * (*pi));

	if (a > *pi) a -= 2 * (*pi);
	if (a < -*pi) a += 2 * (*pi);

	double v = 0;
	double clen = 1;

	for (int i = 0; i < 16; i++) {
		v += clen;
		clen *= -a * a / ((2 * i + 1) * (2 * i + 2));
	}
	if (abs1(v) < 1e-10) return 0.0;

	return v;
}
double tangens(double a) {
	double c = sinus(a);
	double d = cosinus(a);

	if (abs1(d) < 1e-10) {
		return NAN1;
	}

	if (abs1(c) < 1e-10) {
		return 0.0;
	}

	return c / d;
}
double odmocnina(double a, double b) {
	if (b <= 0 || b != (int)b)
		return NAN1;

	if (a == 0)
		return 0;

	if (a < 0) {
		if ((int)b % 2 == 0)
			return NAN1;

		return -odmocnina(-a, b);
	}

	double x = a;

	for (int i = 0; i < 100; i++) {
		x = (1.0 / b) *
			((x * (b - 1)) + (a / celomocneni(x, b - 1)));
	}

	return x;
}
double arctg(double a) {
	double vysledek = 0;
	double znamenko = 1;

	if (a > 1) {
		a = 1 / a;
		znamenko = -1;
		vysledek = (*pi) / 2;
	}
	else if (a < -1) {
		a = 1 / a;
		znamenko = -1;
		vysledek = -(*pi) / 2;
	}

	double u = a / (1 + odmocnina(1 + mocnina(a, 2), 2));
	double v = 0;
	double clen = u;

	for (int i = 0; i < 100; i++) {
		v += mocnina(-1, i) * clen / (2 * i + 1);
		clen *= u * u;
	}

	return vysledek + znamenko * 2 * v;
}
double arcsin(double x) {
	if (x == 1) return (*pi) / 2;
	if (x == -1) return -(*pi) / 2;
	if (abs1(x) > 1) return NAN1; // chyba
	return arctg(x / odmocnina(1 - mocnina(x, 2), 2));
}
double arccos(double x) {
	if (abs1(x) > 1) return NAN1; // chyba
	return (*pi) / 2 - arcsin(x);
}


double kvadratickarovnice(double a, double b, double c) {

	if (a == 0) {
		return -1; // Není kvadratická rovnice
	}

	double D = mocnina(b, 2) - (4 * a * c);

	// Ošetření nepřesnosti výpočtu diskriminantu
	double tolerance = 1e-12 * (b * b + abs1(4 * a * c));

	if (abs1(D) <= tolerance) {
		D = 0;
	}

	if (D > 0) {
		*x1 = (-b + odmocnina(D, 2)) / (2 * a);
		*x2 = (-b - odmocnina(D, 2)) / (2 * a);
		return 1;
	}

	if (D == 0) {
		*x1 = -b / (2 * a);
		*x2 = *x1;
		return 0;
	}

	if (D < 0) {
		*x1 = -b / (2 * a);
		*x2 = odmocnina(abs1(D), 2) / abs1(2 * a);
		return 2;
	}

	return -1;
}

double ctof(double a) {//celsius to fehreint
	return (9.0 / 5.0) * a + 32;
}

double ftoc(double a) {
	return (5.0 / 9.0) * (a - 32);//fehreint to celsius
}

double ftok(double a) {
	return (5.0 / 9.0) * (a + 459.67);//fehreint to kelvin
}

double ktof(double a) {
	return (9.0 / 5.0)*(a - 459.67);//kelvin to fehreint
}

double ctok(double a) {//celsius to kelvin
	return a + 273.15;
}

double ktoc(double a) {//kelvin to celsius
	return a - 273.15;
}
void komplexnialscitani(struct komplexni u, struct komplexni v, struct komplexni* w) {//soucest komplexniho cisla v algebraickem tvaru
	w->real = u.real + v.real;
	w->imag = u.imag + v.imag;
}

void komplexnialodecitani(struct komplexni u, struct komplexni v, struct komplexni* w) {//odecitani komplexniho cisla v algebraickem tvaru
	w->real = u.real - v.real;
	w->imag = u.imag - v.imag;
}

void komplexnialonasobeni(struct komplexni u, struct komplexni v, struct komplexni* w) {//soucin komplexniho cisla v algebraickem tvaru
	w->real = (u.real * v.real) - (u.imag * v.imag);
	w->imag = (u.real * v.imag) + (u.imag * v.real);
}

void komplexnialodeleni(struct komplexni u, struct komplexni v, struct komplexni* w) {//deleni komplexniho cisla v algebraickem tvaru
	double jmenovatel = (v.real * v.real) + (v.imag * v.imag);

	if (jmenovatel != 0) {
		w->real = ((u.real * v.real) + (u.imag * v.imag)) / jmenovatel;
		w->imag = ((u.imag * v.real) - (u.real * v.imag)) / jmenovatel;
	}
	else {
		w->real = NAN1;
		w->imag = NAN1;
	}
}

struct goniometricky {
	double r;
	double phi;
};

// Prevod algebraickeho tvaru na goniometricky
void komplexnigoniometricky(struct komplexni z, double* r, double* phi)
{
	*r = odmocnina(z.real * z.real + z.imag * z.imag, 2);

	if (z.real > 0) {
		*phi = arctg(z.imag / z.real);
	}
	else if (z.real < 0 && z.imag >= 0) {
		*phi = arctg(z.imag / z.real) + *pi;
	}
	else if (z.real < 0 && z.imag < 0) {
		*phi = arctg(z.imag / z.real) - *pi;
	}
	else if (z.real == 0 && z.imag > 0) {
		*phi = *pi / 2;
	}
	else if (z.real == 0 && z.imag < 0) {
		*phi = -*pi / 2;
	}
	else {
		*phi = 0; // Argument nuly neni definovany.
	}
}

// Prevod goniometrickeho tvaru na algebraicky
void goniometrickyNaKomplexni(struct goniometricky z, struct komplexni* w)
{
	w->real = z.r * cosinus(z.phi);
	w->imag = z.r * sinus(z.phi);
}


void gonioscitani(struct goniometricky u,//scitani komplexni cisel v goniometricke tvaru 
	struct goniometricky v,
	struct goniometricky* w)
{
	struct komplexni a, b, c;

	goniometrickyNaKomplexni(u, &a);
	goniometrickyNaKomplexni(v, &b);

	komplexnialscitani(a, b, &c);

	komplexnigoniometricky(c, &w->r, &w->phi);
}


void gonioodcitani(struct goniometricky u, //odecitani komplexni cisel v goniometricke tvaru 
	struct goniometricky v,
	struct goniometricky* w)
{
	struct komplexni a, b, c;

	goniometrickyNaKomplexni(u, &a);
	goniometrickyNaKomplexni(v, &b);

	komplexnialodecitani(a, b, &c);

	komplexnigoniometricky(c, &w->r, &w->phi);
}


void gonionasobeni(struct goniometricky u,//nasobeni komplexni cisel v goniometricke tvaru 
	struct goniometricky v,
	struct goniometricky* w)
{
	w->r = u.r * v.r;
	w->phi = u.phi + v.phi;
}


void goniodeleni(struct goniometricky u, //deleni komplexni cisel v goniometricke tvaru 
	struct goniometricky v,
	struct goniometricky* w)
{
	if (v.r == 0) return;

	w->r = u.r / v.r;
	w->phi = u.phi - v.phi;
}
double dtor(double a) {//stupnu to radiany
	double v = 0;

	v = (*pi / 180) * a;
	return v;

}
double rtod(double a) {//radiany to stupne
	double v = 0;

	v = (180 / *pi) * a;
	return v;

}

}
