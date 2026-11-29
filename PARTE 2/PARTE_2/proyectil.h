#ifndef PROYECTIL_H
#define PROYECTIL_H

#include <QGraphicsEllipseItem>
#include <QBrush>
#include <QPen>

class Proyectil : public QGraphicsEllipseItem {
private:
    double x, y;
    double vx, vy;
    double masa;
    double radio;
    bool activo;

public:
    Proyectil(double x, double y, double vx, double vy, double masa, double radio);

    void mover(double dt, double gravedad);
    double getRapidez() const;

    // Getters
    double getX() const;
    double getY() const;
    double getVx() const;
    double getVy() const;
    double getMasa() const;
    double getRadio() const;
    bool isActivo() const;

    // Setters
    void setPosicion(double nuevaX, double nuevaY);
    void setVelocidad(double nuevaVx, double nuevaVy);
    void setActivo(bool estado);
};

#endif // PROYECTIL_H