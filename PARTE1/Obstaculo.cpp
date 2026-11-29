#include "Obstaculo.h"

Obstaculo::Obstaculo(int id, double x, double y, double lado, double coefRestitucion)
    : id(id), x(x), y(y), lado(lado), coefRestitucion(coefRestitucion) {}

int Obstaculo::getId() const { return id; }
double Obstaculo::getX() const { return x; }
double Obstaculo::getY() const { return y; }
double Obstaculo::getLado() const { return lado; }
double Obstaculo::getCoefRestitucion() const { return coefRestitucion; }

double Obstaculo::getXMin() const { return x - (lado / 2.0); }
double Obstaculo::getXMax() const { return x + (lado / 2.0); }
double Obstaculo::getYMin() const { return y - (lado / 2.0); }
double Obstaculo::getYMax() const { return y + (lado / 2.0); }