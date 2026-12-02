#ifndef BLOQUE_H
#define BLOQUE_H

#include <QGraphicsRectItem>
#include <QGraphicsTextItem>
#include <QBrush>
#include <QPen>
#include <QFont>

class Bloque : public QGraphicsRectItem {
private:
    int jugadorDueno;
    double resistencia;
    double coefRestitucion;
    double factorDanio;
    bool destruido;
    QGraphicsTextItem* textoResistencia;

    void actualizarTexto();

public:
    Bloque(int jugadorDueno, double x, double y, double ancho, double alto,
           double resistencia, double coefRestitucion, double factorDanio, QColor color);

    bool recibirImpacto(double masaProyectil, double rapidezImpacto);

    int getJugadorDueno() const;
    double getCoefRestitucion() const;
    bool isDestruido() const;
};

#endif // BLOQUE_H