#include "proyectil.h"
#include "fisica.h"
#include <cmath>

Proyectil::Proyectil(Tipo tipoProyectil, qreal xInicial, qreal yInicial,
                     qreal velX, qreal velY, int danoBase, QGraphicsItem* parent)
    : QGraphicsPixmapItem(parent),
    tipo(tipoProyectil),
    rx(xInicial),
    ry(yInicial),
    vx(velX),
    vy(velY),
    dano(danoBase) {

    // CORREGIDO: antes cada bala creaba una HojaSprites nueva y volvia a
    // cargar "sprites/proyectiles.png" desde disco. Con 20 balas en
    // pantalla eran 20 cargas por segundo -> tirones.
    // Ahora la hoja es static: se carga 1 sola vez y se reutiliza.
    static HojaSprites hojaCompartida;
    static bool hojaCargada = false;
    if (!hojaCargada) {
        hojaCompartida.cargar("sprites/proyectiles.png", 20, 20, 4, 1, 100.0f,
                              QColor(245, 200, 50));
        hojaCargada = true;
    }
    // Fila 0, columna = tipo. Col 0: jugador, 1: enemigo, 2: cañon, 3: lanzable
    QPixmap pix = hojaCompartida.obtenerSprite(0, static_cast<int>(tipo));
    setPixmap(pix);
    setTransformOriginPoint(pix.width() / 2.0, pix.height() / 2.0);
    setZValue(15);

    switch (tipo) {
    case BALA_JUGADOR:
        radio_px = 6.0; masa_kg = 0.02; e_restitucion = 0.0;
        rebotesRestantes = 0; usaGravedad = false; elastico = false; tiempoVida_s = 2.2;
        break;
    case BALA_ENEMIGO:
        radio_px = 6.0; masa_kg = 0.02; e_restitucion = 0.0;
        rebotesRestantes = 0; usaGravedad = false; elastico = false; tiempoVida_s = 2.6;
        break;
    case BALA_CANION:
        radio_px = 11.0; masa_kg = 5.4; e_restitucion = 1.0;
        rebotesRestantes = 5; usaGravedad = false; elastico = true; tiempoVida_s = 8.5;
        break;
    case ARMA_LANZABLE:
        radio_px = 10.0; masa_kg = 1.2; e_restitucion = 0.55;
        rebotesRestantes = 2; usaGravedad = true; elastico = true; tiempoVida_s = 3.5;
        break;
    }
    sincronizarGrafico();
}

void Proyectil::setEstadoFisico(qreal nuevoCx, qreal nuevoCy, qreal nuevoVx, qreal nuevoVy) {
    rx = nuevoCx; ry = nuevoCy; vx = nuevoVx; vy = nuevoVy;
    sincronizarGrafico();
}

void Proyectil::sincronizarGrafico() {
    QPixmap p = pixmap();
    // Si pixmap esta vacio (fallo la carga), no dividir por 0 ni mover a (0,0)
    if (p.isNull()) { setPos(rx, ry); return; }
    setPos(rx - p.width() / 2.0, ry - p.height() / 2.0);
    setRotation(thetaVisual_deg);
}

void Proyectil::actualizar(qreal dt, const QList<QRectF>& muros,
                           qreal anchoMundo, qreal altoMundo) {
    if (!activo) return;
    tiempoVida_s -= dt;
    if (tiempoVida_s <= 0.0) { activo = false; return; }

    if (usaGravedad) {
        Fisica::integrarMRUA(rx, ry, vx, vy, 0.0, Fisica::g, dt);
        thetaVisual_deg += 420.0 * dt;
    } else {
        rx += vx * dt; ry += vy * dt;
        if (tipo == BALA_CANION) thetaVisual_deg += 260.0 * dt;
    }

    // Recorre los elementos indicados.
    for (const QRectF& muro : muros) {
        if (elastico) {
            if (Fisica::colisionElasticaEsferaMuro(rx, ry, radio_px, vx, vy, muro, e_restitucion)) {
                if (rebotesRestantes > 0) rebotesRestantes--;
                // Ejecuta la rama alternativa.
                else { activo = false; return; }
            }
        } else {
            QRectF r(rx - radio_px, ry - radio_px, radio_px * 2.0, radio_px * 2.0);
            if (r.intersects(muro)) { activo = false; return; }
        }
    }

    if (elastico && tipo == BALA_CANION) {
        bool reboto = false;
        if (rx - radio_px < 0.0) { rx = radio_px; vx = std::abs(vx) * e_restitucion; reboto = true; }
        // Ejecuta la rama alternativa.
        else if (rx + radio_px > anchoMundo) { rx = anchoMundo - radio_px; vx = -std::abs(vx) * e_restitucion; reboto = true; }
        if (ry - radio_px < 0.0) { ry = radio_px; vy = std::abs(vy) * e_restitucion; reboto = true; }
        else if (ry + radio_px > altoMundo) { ry = altoMundo - radio_px; vy = -std::abs(vy) * e_restitucion; reboto = true; }
        if (reboto) {
            if (rebotesRestantes > 0) rebotesRestantes--;
            // Ejecuta la rama alternativa.
            else { activo = false; return; }
        }
    } else {
        if (rx < -30.0 || rx > anchoMundo + 30.0 || ry < -30.0 || ry > altoMundo + 30.0) {
            activo = false; return;
        }
    }
    sincronizarGrafico();
}
