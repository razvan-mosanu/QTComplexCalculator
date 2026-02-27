#include "AlgoritmiMatematici.h"
#include <cmath>

double AlgoritmiMatematici::Ridicare_la_Putere(double a, int b)
{
    double rez = 1;
    while(b > 0)
    {
        if(b % 2 == 1) rez = rez * a;
        a *= a;
        b /= 2;
    }
    return rez;
}

double AlgoritmiMatematici::Radical(double a, double b)
{
    b = (int)b;
    if (b == 0) return 1;
    double x = a / b;
    double epsilon = 0.000001;
    double diferenta;
    do
    {
        double xNext = (1.0 / b) * ((b - 1) * x + a / AlgoritmiMatematici::Ridicare_la_Putere(x, b - 1));
        diferenta = std::abs(xNext - x);
        x = xNext;
    } while (diferenta > epsilon);
    return x;
}

