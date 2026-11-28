#include "mejora.h"
#include "jugador.h"
#include "arma.h"
#include <cmath>

Mejora::Mejora(Tipo tipoMejora, int valorMejora, QGraphicsItem* parent)
    : Objeto(parent), tipo(tipoMejora), valor(valorMejora) {

    // Hoja de sprites de mejoras:
    // "sprites/mejoras.png" → 3 columnas × 1 fila, sprite de 34×34 px, escala 100%
    // Columna 0: Salud (+vida), Columna 1: Municion (+balas), Columna 2: Velocidad (+rapidez)
    hoja.cargar("sprites/mejoras.png", 34, 34, 3, 1, 100.0f);
    setPixmap(hoja.obtenerSprite(0, static_cast<int>(tipo)));
    setZValue(10);
}

Mejora::~Mejora() {}

void Mejora::setPosicionBase(qreal x, qreal y) {
    baseY = y;
    setPos(x, y);
}

void Mejora::actualizarAnimacion(qreal dt) {
    if (recogida) return;
    tiempoAnim += dt;
    setY(baseY + std::sin(tiempoAnim * 4.0) * 4.0);
}

void Mejora::interactuar() {
    recogida = true;
    interactuable = false;
    setVisible(false);
}

void Mejora::aplicarA(Jugador* jugador) {
    if (recogida || !jugador) return;

    switch (tipo) {
    case SALUD:
        jugador->curar(valor);
        break;
    case MUNICION:
        if (jugador->getArmaEquipada()) {
            jugador->getArmaEquipada()->recargar(valor);
        }
        break;
    case VELOCIDAD:
        jugador->aplicarModificadorVelocidad(1.42, 6.0);
        break;
    }
    interactuar();
}
