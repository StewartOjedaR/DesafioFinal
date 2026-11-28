#include "trampa.h"
#include "fisica.h"
#include <cmath>

PenduloPuas::PenduloPuas(qreal pivoteX, qreal pivoteY, qreal longitud_px,
                         qreal theta0_rad, int danoGolpe, QGraphicsItem* parent)
    : QGraphicsPixmapItem(parent),
    xPivote(pivoteX), yPivote(pivoteY), L_px(longitud_px),
    theta_rad(theta0_rad), omega_rad_s(0.0), dano(danoGolpe)
{
    hoja.cargar("sprites/bola_puas.png", 38, 38, 1, 1, 100.0f);
    setPixmap(hoja.obtenerSprite(0, 0));
    setTransformOriginPoint(hoja.obtenerSprite(0,0).width()  / 2.0,
                            hoja.obtenerSprite(0,0).height() / 2.0);
    Fisica::posicionMasaPendular(xPivote, yPivote, L_px, theta_rad, xMasa, yMasa);
    setZValue(16);
    QPixmap pix = hoja.obtenerSprite(0, 0);
    setPos(xMasa - pix.width() / 2.0, yMasa - pix.height() / 2.0);
}

void PenduloPuas::actualizar(qreal dt) {
    Fisica::actualizarPenduloSimple(theta_rad, omega_rad_s, L_px, Fisica::g, 0.0, dt);
    Fisica::posicionMasaPendular(xPivote, yPivote, L_px, theta_rad, xMasa, yMasa);
    QPixmap pix = pixmap();
    setPos(xMasa - pix.width() / 2.0, yMasa - pix.height() / 2.0);
}

void PenduloPuas::velocidadTangencial(qreal& outVx, qreal& outVy) const {
    Fisica::velocidadTangencialPendular(L_px, theta_rad, omega_rad_s, outVx, outVy);
}

// ============================================================
// Canion
// ============================================================

Canion::Canion(qreal x, qreal y, qreal dirDisparoX, qreal dirDisparoY,
               qreal intervalo, qreal rapidezBala, QGraphicsItem* parent)
    : QGraphicsPixmapItem(parent),
    dirX(dirDisparoX), dirY(dirDisparoY),
    velocidadBala(rapidezBala),
    intervaloDisparo(intervalo),
    timerDisparo(intervalo * 0.4)
{
    hoja.cargar("sprites/canion.png", 60, 46, 1, 1, 100.0f);

    // antes volteaba con setTransform(QTransform::fromScale(-1,1))
    // + un setX manual. Eso voltea alrededor del origen (0,0) y rompe
    // sceneBoundingRect() / bocaCanion() si luego mueves el cañon.
    // Ahora usas el mismo volteo que Personaje: el 3er parametro de
    // obtenerSprite(fila, col, voltear). El pixmap ya sale volteado y
    // la posicion / hitbox quedan limpias.
    // tu sprite base mira a la izquierda
    bool voltear = (dirX > 0.0); 
    setPixmap(hoja.obtenerSprite(0, 0, voltear));
    setPos(x, y);
    setZValue(12);
    // Sin QTransform: no hace falta compensar con setX(x + width)
}

bool Canion::actualizar(qreal dt) {
    timerDisparo -= dt;
    if (timerDisparo <= 0.0) {
        timerDisparo = intervaloDisparo;
        return true;
    }
    return false;
}

QPointF Canion::bocaCanion() const {
    QRectF r = sceneBoundingRect();
    if (dirX < 0.0) return QPointF(r.left(), r.center().y());
    return QPointF(r.right(), r.center().y());
}
