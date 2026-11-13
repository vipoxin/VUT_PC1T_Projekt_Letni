#pragma once
// funkcematematicke.cpp: Definuje vstupní bod pro aplikaci.
//

#include "stdio.h"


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
	double v = 0;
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

