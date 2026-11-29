#include "Bloque.h"
#include <cmath>

Bloque::Bloque(int jugadorDueno, double x, double y, double ancho, double alto,
               double resistencia, double coefRestitucion, double factorDanio, QColor color)
    : QGraphicsRectItem(0, 0, ancho, alto),
    jugadorDueno(jugadorDueno), resistencia(resistencia),
    coefRestitucion(coefRestitucion), factorDanio(factorDanio), destruido(false) {
    setPos(x, y);
    setBrush(QBrush(color));
    setPen(QPen(Qt::black, 2));

    textoResistencia = new QGraphicsTextItem(this);
    QFont fuente("Arial", 10, QFont::Bold);
    textoResistencia->setFont(fuente);
    textoResistencia->setDefaultTextColor(Qt::black);
    actualizarTexto();
}

void Bloque::actualizarTexto() {
    int valorMostrar = std::max(0, static_cast<int>(std::round(resistencia)));
    textoResistencia->setPlainText(QString::number(valorMostrar));
    // Centrar el número dentro del rectángulo
    QRectF r = rect();
    QRectF tr = textoResistencia->boundingRect();
    textoResistencia->setPos((r.width() - tr.width()) / 2.0, (r.height() - tr.height()) / 2.0);
}

bool Bloque::recibirImpacto(double masaProyectil, double rapidezImpacto) {
    if (destruido) return false;

    double danio = factorDanio * masaProyectil * rapidezImpacto;
    resistencia -= danio;
    actualizarTexto();

    if (resistencia <= 0.0) {
        destruido = true;
        setVisible(false);
        return true;
    }
    return false;
}

int Bloque::getJugadorDueno() const { return jugadorDueno; }
double Bloque::getCoefRestitucion() const { return coefRestitucion; }
bool Bloque::isDestruido() const { return destruido; }