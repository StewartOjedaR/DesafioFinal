#ifndef PROYECTIL_H
#define PROYECTIL_H

#include <QGraphicsPixmapItem>
#include <QList>
#include <QRectF>
#include "hojasprites.h"

class Proyectil : public QGraphicsPixmapItem {
public:
    enum Tipo {
        BALA_JUGADOR = 0,
        BALA_ENEMIGO = 1,
        BALA_CANION = 2,
        ARMA_LANZABLE = 3
    };

private:
    Tipo tipo;
    // Posicion horizontal del centro [px]
    qreal rx = 0.0;
    // Posicion vertical del centro [px]
    qreal ry = 0.0;
    // Velocidad horizontal [px/s]
    qreal vx = 0.0;             
    // Velocidad vertical [px/s]
    qreal vy = 0.0;             
    // Radio de colision R [px]
    qreal radio_px = 6.0;       
    // Masa del proyectil m [kg]
    qreal masa_kg = 1.0;        
    // Coeficiente de restitucion e ∈ [0, 1]
    qreal e_restitucion = 1.0;  
    int dano = 20;
    int rebotesRestantes = 0;
    bool usaGravedad = false;
    bool elastico = false;
    bool activo = true;
    qreal tiempoVida_s = 5.0;
    qreal thetaVisual_deg = 0.0;

public:
    Proyectil(Tipo tipoProyectil, qreal xInicial, qreal yInicial,
              qreal velX, qreal velY, int danoBase, QGraphicsItem* parent = nullptr);

    void actualizar(qreal dt, const QList<QRectF>& muros,
                    qreal anchoMundo, qreal altoMundo);

    Tipo getTipo() const { return tipo; }
    int getDano() const { return dano; }
    bool isActivo() const { return activo; }
    void desactivar() { activo = false; }
    bool esElastico() const { return elastico; }
    bool esDelJugador() const { return tipo == BALA_JUGADOR || tipo == ARMA_LANZABLE; }

    qreal getCx() const { return rx; }
    qreal getCy() const { return ry; }
    qreal getRadio() const { return radio_px; }
    qreal getMasa() const { return masa_kg; }
    qreal getVx() const { return vx; }
    qreal getVy() const { return vy; }

    void setEstadoFisico(qreal nuevoCx, qreal nuevoCy, qreal nuevoVx, qreal nuevoVy);
    void sincronizarGrafico();
};

// PROYECTIL_H
#endif 
