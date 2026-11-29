#ifndef RIVAL_H
#define RIVAL_H

#include <QGraphicsRectItem>
#include <QGraphicsTextItem>
#include <QBrush>
#include <QPen>

class Rival : public QGraphicsRectItem {
private:
    int jugadorDueno; // 1 o 2

public:
    Rival(int jugadorDueno, double x, double y, double ancho, double alto);
    int getJugadorDueno() const;
};

#endif // RIVAL_H