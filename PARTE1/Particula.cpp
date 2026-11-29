#include "Particula.h"

Particula::Particula(int id, double x, double y, double vx, double vy, double masa, double radio)
    : id(id), x(x), y(y), vx(vx), vy(vy), masa(masa), radio(radio), activa(true) {}

void Particula::mover(double dt) {
    if (!activa) return;
    // Movimiento rectilíneo uniforme en tiempo discreto
    x += vx * dt;
    y += vy * dt;
}

int Particula::getId() const { return id; }
double Particula::getX() const { return x; }
double Particula::getY() const { return y; }
double Particula::getVx() const { return vx; }
double Particula::getVy() const { return vy; }
double Particula::getMasa() const { return masa; }
double Particula::getRadio() const { return radio; }
bool Particula::isActiva() const { return activa; }

void Particula::setPosicion(double nuevaX, double nuevaY) {
    x = nuevaX;
    y = nuevaY;
}

void Particula::setVelocidad(double nuevaVx, double nuevaVy) {
    vx = nuevaVx;
    vy = nuevaVy;
}

void Particula::setMasa(double nuevaMasa) { masa = nuevaMasa; }
void Particula::setRadio(double nuevoRadio) { radio = nuevoRadio; }
void Particula::setActiva(bool estado) { activa = estado; }