#include "Proyectil.h"
#include <cmath>

Proyectil::Proyectil(double x, double y, double vx, double vy, double masa, double radio)
    : QGraphicsEllipseItem(-radio, -radio, radio * 2, radio * 2),
    x(x), y(y), vx(vx), vy(vy), masa(masa), radio(radio), activo(true) {
    setBrush(QBrush(Qt::red));
    setPen(QPen(Qt::darkRed, 1.5));
    setPos(x, y);
}

void Proyectil::mover(double dt, double gravedad) {
    if (!activo) return;
    // En Qt el eje Y apunta hacia abajo, por lo que la gravedad suma en Y
    vy += gravedad * dt;
    x += vx * dt;
    y += vy * dt;
    setPos(x, y);
}

double Proyectil::getRapidez() const {
    return std::sqrt(vx * vx + vy * vy);
}

double Proyectil::getX() const { return x; }
double Proyectil::getY() const { return y; }
double Proyectil::getVx() const { return vx; }
double Proyectil::getVy() const { return vy; }
double Proyectil::getMasa() const { return masa; }
double Proyectil::getRadio() const { return radio; }
bool Proyectil::isActivo() const { return activo; }

void Proyectil::setPosicion(double nuevaX, double nuevaY) {
    x = nuevaX;
    y = nuevaY;
    setPos(x, y);
}

void Proyectil::setVelocidad(double nuevaVx, double nuevaVy) {
    vx = nuevaVx;
    vy = nuevaVy;
}

void Proyectil::setActivo(bool estado) {
    activo = estado;
    setVisible(estado);
}