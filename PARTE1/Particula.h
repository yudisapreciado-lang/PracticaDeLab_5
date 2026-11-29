#ifndef PARTICULA_H
#define PARTICULA_H

class Particula {
private:
    int id;
    double x, y;       // Posición
    double vx, vy;     // Velocidad
    double masa;
    double radio;
    bool activa;       // false si fue absorbida en una colisión inelástica

public:
    Particula(int id, double x, double y, double vx, double vy, double masa, double radio);

    // Actualiza la posición en un intervalo dt
    void mover(double dt);

    // Getters
    int getId() const;
    double getX() const;
    double getY() const;
    double getVx() const;
    double getVy() const;
    double getMasa() const;
    double getRadio() const;
    bool isActiva() const;

    // Setters
    void setPosicion(double nuevaX, double nuevaY);
    void setVelocidad(double nuevaVx, double nuevaVy);
    void setMasa(double nuevaMasa);
    void setRadio(double nuevoRadio);
    void setActiva(bool estado);
};

#endif // PARTICULA_H
