#ifndef BLOQUE_H
#define BLOQUE_H

#include <QGraphicsRectItem>
#include <QGraphicsTextItem>
#include <QBrush>
#include <QPen>
#include <QFont>

class Bloque : public QGraphicsRectItem {
private:
    int jugadorDueno;       // 1 o 2
    double resistencia;     // Ej: 100 o 200
    double coefRestitucion; // Pérdida de energía al rebotar (ej. 0.6)
    double factorDanio;     // Constante k en Daño = k * masa * v_impacto
    bool destruido;
    QGraphicsTextItem* textoResistencia;

    void actualizarTexto();

public:
    Bloque(int jugadorDueno, double x, double y, double ancho, double alto,
           double resistencia, double coefRestitucion, double factorDanio, QColor color);

    // Aplica el daño por momento lineal y retorna true si el bloque se destruye
    bool recibirImpacto(double masaProyectil, double rapidezImpacto);

    int getJugadorDueno() const;
    double getCoefRestitucion() const;
    bool isDestruido() const;
};

#endif // BLOQUE_H