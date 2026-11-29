#include "Rival.h"
#include <QFont>

Rival::Rival(int jugadorDueno, double x, double y, double ancho, double alto)
    : QGraphicsRectItem(0, 0, ancho, alto), jugadorDueno(jugadorDueno) {
    setPos(x, y);
    setBrush(QBrush(jugadorDueno == 1 ? QColor(59, 130, 246) : QColor(16, 185, 129)));
    setPen(QPen(Qt::black, 2));

    QGraphicsTextItem* etiqueta = new QGraphicsTextItem(
        QString("J%1").arg(jugadorDueno), this);
    etiqueta->setFont(QFont("Arial", 9, QFont::Bold));
    etiqueta->setDefaultTextColor(Qt::white);
    QRectF r = rect();
    QRectF tr = etiqueta->boundingRect();
    etiqueta->setPos((r.width() - tr.width()) / 2.0, (r.height() - tr.height()) / 2.0);
}

int Rival::getJugadorDueno() const { return jugadorDueno; }