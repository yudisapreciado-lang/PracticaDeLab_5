#ifndef OBSTACULO_H
#define OBSTACULO_H

class Obstaculo {
private:
    int id;
    double x, y;             // Coordenadas del centro del cuadrado
    double lado;             // Longitud del lado del cuadrado
    double coefRestitucion;  // Coeficiente 'e' (entre 0 y 1)

public:
    Obstaculo(int id, double x, double y, double lado, double coefRestitucion);

    // Getters de posición y propiedades
    int getId() const;
    double getX() const;
    double getY() const;
    double getLado() const;
    double getCoefRestitucion() const;

    // Métodos auxiliares para obtener los bordes del cuadrado
    double getXMin() const;
    double getXMax() const;
    double getYMin() const;
    double getYMax() const;
};

#endif // OBSTACULO_H