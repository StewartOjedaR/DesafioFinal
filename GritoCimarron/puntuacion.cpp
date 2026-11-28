#include "puntuacion.h"
#include <QString>

Puntuacion::Puntuacion(QGraphicsItem* parent)
    : QGraphicsTextItem(parent), puntosActuales(0), recordMaximo(0) {

    setDefaultTextColor(Qt::yellow);
    setFont(QFont("Arial", 16, QFont::Bold));
    actualizarTexto();
}

Puntuacion::~Puntuacion() {}

void Puntuacion::agregarPuntos(int cantidad) {
    puntosActuales += cantidad;
    if (puntosActuales > recordMaximo) {
        recordMaximo = puntosActuales;
    }
    actualizarTexto();
}

void Puntuacion::agregarPuntosRehen(int recompensas) {
    agregarPuntos(recompensas);
}

void Puntuacion::agregarPuntosEnemigo(int puntosEnemigo) {
    agregarPuntos(puntosEnemigo);
}

int Puntuacion::calcularBonusFinalNivel(int tiempoRestanteSeg, int vidasRestantes) {
    int bonus = qMax(0, tiempoRestanteSeg) * 15 + qMax(0, vidasRestantes) * 200;
    agregarPuntos(bonus);
    return bonus;
}

void Puntuacion::reiniciarPuntos() {
    puntosActuales = 0;
    actualizarTexto();
}

int Puntuacion::getPuntosActuales() const {
    return puntosActuales;
}

int Puntuacion::getRecordMaximo() const {
    return recordMaximo;
}

void Puntuacion::actualizarTexto() {
    setPlainText(QString("Puntos: %1 | Récord: %2")
                     .arg(puntosActuales)
                     .arg(recordMaximo));
}
