// funkcematematicke.cpp: Definuje vstupní bod pro aplikaci.
//

#include "stdio.h"
struct komplexni {
	double real;
	double imag;
};
double x1hodnota = 0;
double x2hodnota = 0;
double* x1 = &x1hodnota;
double* x2 = &x2hodnota;

double nula1 = 0;
double nula = 0;
double* pi = &nula;
double* e= &nula1;


using namespace std;
double abs1(double a) {
	if (a < 0) {
		return -a;
	}
	return a;
}
double fmod1(double a, double b) {
	double v = 0;
	for (int i = 0;i * b <= a;i++) {
		v = a - (i * b);
	}return v;
}
double celomocneni(double a, int b) {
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
double ln(double a) {
	double v = 0;

	for (int i = 0;i < 30;i++) {
		v += 1.0 / (2 * i + 1) * celomocneni((a - 1) / (a + 1), (2 * i + 1));
	}
	return 2 * v;
}
double exp1(double x) {
	double v = 0;
	double clen = 1;

	for (int i = 0; i < 30; i++) {
		v += clen;
		clen *= x / (i + 1);
	}

	return v;
}
double f(int b) {
	if (b > 0) {

		double v = 1;

		for (int i = 1; i <= b; i++) {
			v *= i;
		}

		return v;
	}
}



void e1() {
	double v = 1;
	for (int i = 1;i <= 20;i++) {
		v += 1.0 / f(i);
	}
	*e = v;

}

double mocnina(double a, double b) {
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

}





void pi1() {
	double a = 0;
	double b = 0;

	for (int i = 0; i < 20; i++) {
		double znamenko = (i % 2 == 0) ? 1.0 : -1.0;

		a += znamenko /
			((2 * i + 1) * celomocneni(5, 2 * i + 1));

		b += znamenko /
			((2 * i + 1) * celomocneni(239, 2 * i + 1));
	}

	*pi = 16 * a - 4 * b;
}
double log10(double a) {
	if (a > 0) {
		double v = ln(a) / ln(10);
		return v;
	}return -1255551566116515164;
}
double logx(double a,double b) {
	if (a > 0) {
		double v = ln(b) / ln(a);
		return v;
	}return -1255551566116515164;
}
double plus(double a, double b)
{
    return a + b;
}
double minus(double a, double b)
{
	return a - b;
}
double krat(double a, double b) {

	return a * b;
}
double deleno(double a, double b) {

	if (b != 0) {
		return a / b;
	}
	else return 0;


}
double sinus(double a) {
	double k = a / (2 * (*pi));
	a -= k * (2 * (*pi));

	double v = 0;
	double clen = a;

	for (int i = 0; i < 16; i++) {
		v += clen;
		clen *= -a * a / ((2 * i + 2) * (2 * i + 3));
	}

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
		return -122566;
	}

	if (abs1(c) < 1e-10) {
		return 0.0;
	}

	return c / d;
}
double odmocnina(double a,double b) {

	double x = a;
	for (int i = 0;i < 30;i++) {

		x = (1.0 / b) * ((x * (b - 1)) + (a / mocnina(x, (b - 1))));
	} return x;
}
double arctg(double a) {
	double vysledek = 0;
	double znamenko = 1;

	if (a > 1) {
		a = 1 / a;
		znamenko = 1;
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
	if (abs1(x) > 1) return 0; // chyba
	return arctg(x / odmocnina(1 - mocnina(x, 2), 2));
}
	double arccos(double x) {
		if (abs1(x) > 1) return 0; // chyba
		return (*pi) / 2 - arcsin(x);
	}


double kvadratickarovnice(double a, double b, double c) {
	

	double D = mocnina(b, 2) - (4 * a * c);
		if(D>0){
			*x1 = ((b * (-1)) + odmocnina(D, 2)) / (2 * a);
			*x2 = ((b * (-1)) - odmocnina(D, 2)) / (2 * a);
			return 1;
		}if (D == 0) {
			*x1 = ((b * (-1)) / (2 * a));
			*x2 = ((b * (-1)) / (2 * a));
		}if (D < 0) {
			*x1 = -b;
			*x2 = abs1(D);
			return 2;

		}
}
double ctof(double a) {
	return (9.0 / 5.0) * a + 32;
}

double ftoc(double a) {
	return (5.0 / 9.0) * (a - 32);
}

double ftok(double a) {
	return (5.0 / 9.0) * (a + 459.67);
}

double ktof(double a) {
	return (9.0 / 5.0) * a - 459.67;
}

double ctok(double a) {
	return a + 273.15;
}

double ktoc(double a) {
	return a - 273.15;
}
void komplexnialscitani(struct komplexni u, struct komplexni v, struct komplexni* w) {
	w->real = u.real + v.real;
	w->imag = u.imag + v.imag;
}

void komplexnialodecitani(struct komplexni u, struct komplexni v, struct komplexni* w) {
	w->real = u.real - v.real;
	w->imag = u.imag - v.imag;
}

void komplexnialonasobeni(struct komplexni u, struct komplexni v, struct komplexni* w) {
	w->real = (u.real * v.real) - (u.imag * v.imag);
	w->imag = (u.real * v.imag) + (u.imag * v.real);
}

void komplexnialodeleni(struct komplexni u, struct komplexni v, struct komplexni* w) {
	double jmenovatel = (v.real * v.real) + (v.imag * v.imag);

	if (jmenovatel == 0) {
		return;
	}

	w->real = ((u.real * v.real) + (u.imag * v.imag)) / jmenovatel;
	w->imag = ((u.imag * v.real) - (u.real * v.imag)) / jmenovatel;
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

// Scitani
void gonioscitani(struct goniometricky u,
	struct goniometricky v,
	struct goniometricky* w)
{
	struct komplexni a, b, c;

	goniometrickyNaKomplexni(u, &a);
	goniometrickyNaKomplexni(v, &b);

	komplexnialscitani(a, b, &c);

	komplexnigoniometricky(c, &w->r, &w->phi);
}

// Odecteni
void gonioodcitani(struct goniometricky u,
	struct goniometricky v,
	struct goniometricky* w)
{
	struct komplexni a, b, c;

	goniometrickyNaKomplexni(u, &a);
	goniometrickyNaKomplexni(v, &b);

	komplexnialodecitani(a, b, &c);

	komplexnigoniometricky(c, &w->r, &w->phi);
}

// Nasobeni
void gonionasobeni(struct goniometricky u,
	struct goniometricky v,
	struct goniometricky* w)
{
	w->r = u.r * v.r;
	w->phi = u.phi + v.phi;
}

// Deleni
void goniodeleni(struct goniometricky u,
	struct goniometricky v,
	struct goniometricky* w)
{
	if (v.r == 0) return;

	w->r = u.r / v.r;
	w->phi = u.phi - v.phi;
}
int main()
{
	pi1();
	e1();

	double a = (*pi);

	printf("========== MATEMATICKE FUNKCE ==========\n");

	printf("\n--- GONIOMETRICKE FUNKCE ---");
	printf("\nsin(pi) = %.10lf", sinus(a));
	printf("\ncos(pi) = %.10lf", cosinus(a));
	printf("\ntg(pi) = %.10lf", tangens(a));

	printf("\n\n--- KONSTANTY ---");
	printf("\npi = %.10lf", *pi);
	printf("\ne = %.10lf", *e);

	printf("\n\n--- EXPONENCIALNI A LOGARITMICKE FUNKCE ---");
	printf("\ne^x = %.10lf", exp1(a));
	printf("\nln(x) = %.10lf", ln(a));
	printf("\nx^y = %.10lf", mocnina(a + 1, a));
	printf("\nlog10(10) = %.10lf", log10(10));
	printf("\nlog2(4) = %.10lf", logx(2, 4));

	printf("\n\n--- FAKTORIAL ---");
	printf("\n100! = %.10lf", f(100));

	printf("\n\n--- ODMOCNINY ---");
	printf("\n3. odmocnina z 27 = %.10lf", odmocnina(27, 3));

	printf("\n\n--- INVERZNI GONIOMETRICKE FUNKCE ---");
	printf("\narctg(1) = %.10lf", arctg(1));
	printf("\narcsin(0.5) = %.10lf", arcsin(0.5));
	printf("\narccos(0.5) = %.10lf", arccos(0.5));

	printf("\n\n--- KVADRATICKE ROVNICE ---");

	if (kvadratickarovnice(1, 2, 5) == 1) {
		printf("\nKoreny: %.10lf, %.10lf", *x1, *x2);
	}

	if (kvadratickarovnice(1, 2, 5) == 2) {
		printf("\nKoreny: %.10lf + %.10lfi, %.10lf - %.10lfi",
			*x1, *x2, *x1, *x2);
	}

	printf("\n\n--- PREVODY TEPLOT ---");
	printf("\n100 C -> F: %.2f", ctof(100));
	printf("\n32 F -> C: %.2f", ftoc(32));
	printf("\n32 F -> K: %.2f", ftok(32));
	printf("\n273.15 K -> F: %.2f", ktof(273.15));
	printf("\n0 C -> K: %.2f", ctok(0));
	printf("\n273.15 K -> C: %.2f", ktoc(273.15));

	printf("\n\n--- KOMPLEXNI CISLA ---");

	struct komplexni u = { 2, 3 };
	struct komplexni v = { 4, 5 };
	struct komplexni w;

	printf("\nPrvni cislo: %.2lf + %.2lfi", u.real, u.imag);
	printf("\nDruhe cislo: %.2lf + %.2lfi", v.real, v.imag);

	komplexnialscitani(u, v, &w);
	printf("\n\nScitani: %.2lf + %.2lfi", w.real, w.imag);

	komplexnialodecitani(u, v, &w);
	printf("\nOdecteni: %.2lf + %.2lfi", w.real, w.imag);

	komplexnialonasobeni(u, v, &w);
	printf("\nNasobeni: %.2lf + %.2lfi", w.real, w.imag);

	komplexnialodeleni(u, v, &w);
	printf("\nDeleni: %.2lf + %.2lfi", w.real, w.imag);

	printf("\n\n========================================\n");

	return 0;
}
