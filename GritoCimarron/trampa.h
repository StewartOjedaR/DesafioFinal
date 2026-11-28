// Inicia la guarda TRAMPA_H contra inclusiones duplicadas.
#ifndef TRAMPA_H
// Define la guarda TRAMPA_H.
#define TRAMPA_H

// Trampas del Nivel 2: pendulo con puas y cañon colonial.
// Ambas clases usan QGraphicsPixmapItem para mostrarse con sprites en la escena.

// Incluye la cabecera QGraphicsPixmapItem.
#include <QGraphicsPixmapItem>
// Incluye la cabecera QPixmap.
#include <QPixmap>
// Incluye la cabecera QPointF.
#include <QPointF>
// Incluye la cabecera hojasprites.h.
#include "hojasprites.h"

// ============================================================
// PenduloPuas — Trampa oscilatoria (Pendulo Simple)
// ============================================================
// Modela un pendulo simple con cuerda rigida de longitud L y una bola con puas.
// Fisica: θ'' = -(g/L)·sin(θ)  → aproximada con integracion de Euler en cada frame.
// La bola se muestra con un sprite, y la cuerda con una linea simple de QGraphicsLineItem.
//
// Justificacion de QGraphicsLineItem para la cuerda:
// La cuerda es un elemento geometrico simple (una linea entre dos puntos),
// no tiene animacion de sprites propia. Usar QGraphicsLineItem es la forma
// mas simple y correcta de dibujar una linea en QGraphicsScene, sin necesidad
// de QPainter personalizado ni sobrecargar paint().
// ============================================================
class PenduloPuas : public QGraphicsPixmapItem {
private:
    // Coordenada X del pivote fijo [px]
    qreal xPivote    = 0.0;      
    // Coordenada Y del pivote fijo [px]
    qreal yPivote    = 0.0;      
    // Longitud de la cuerda L [px]  (~1.40 m real)
    qreal L_px       = 140.0;   
    // Angulo respecto a la vertical θ [rad]
    qreal theta_rad  = 0.0;     
    // Velocidad angular ω = dθ/dt   [rad/s]
    qreal omega_rad_s = 0.0;    
    // Radio de la bola con puas [px]
    qreal R_bola_px  = 19.0;    
    // Daño al colisionar con el jugador
    int   dano       = 25;      

    // Posicion calculada de la masa pendular (bola)
    // X de la bola [px]
    qreal xMasa = 0.0;          
    // Y de la bola [px]
    qreal yMasa = 0.0;          

    // Sprite de la bola con puas
    HojaSprites hoja;           

// Inicia la seccion public de la clase.
public:
    PenduloPuas(qreal pivoteX, qreal pivoteY, qreal longitud_px,
                qreal theta0_rad, int danoGolpe = 25,
                QGraphicsItem* parent = nullptr);

    // Avanza la fisica del pendulo un paso de tiempo dt [s]
    void actualizar(qreal dt);

    // Posicion de la bola en la escena (para detectar colision con el jugador)
    QPointF posicionBola() const { return QPointF(xMasa, yMasa); }
    qreal   getRadioBola() const { return R_bola_px; }
    int     getDano()      const { return dano; }

    // Componentes de la velocidad tangencial de la bola [px/s]
    void velocidadTangencial(qreal& outVx, qreal& outVy) const;

    // QGraphicsPixmapItem ya implementa boundingRect() y paint() automaticamente,
    // ya que usamos setPixmap() con el sprite de la bola.
};

// ============================================================
// Canion — Cañon colonial que dispara balas con rebote elastico (Nivel 2)
// ============================================================
class Canion : public QGraphicsPixmapItem {
private:
    // Direccion horizontal de disparo (normalizada)
    qreal dirX = -1.0;              
    // Direccion vertical de disparo   (normalizada)
    qreal dirY = 0.0;               
    // Rapidez inicial de la bala [px/s]
    qreal velocidadBala  = 360.0;   
    // Tiempo entre disparos [s]
    qreal intervaloDisparo = 2.4;   
    // Tiempo hasta proximo disparo [s]
    qreal timerDisparo   = 1.0;     
    // Daño de cada bala de cañon
    int   danoBala       = 20;      

    // Sprite del cañon
    HojaSprites hoja;               

// Inicia la seccion public de la clase.
public:
    Canion(qreal x, qreal y, qreal dirDisparoX, qreal dirDisparoY,
           qreal intervalo = 2.4, qreal rapidezBala = 360.0,
           QGraphicsItem* parent = nullptr);

    // Devuelve true en el momento exacto en que debe disparar una bala
    bool actualizar(qreal dt);

    // Posicion de la boca del cañon (desde donde sale la bala)
    QPointF bocaCanion() const;

    qreal getDirX()          const { return dirX; }
    qreal getDirY()          const { return dirY; }
    qreal getVelocidadBala() const { return velocidadBala; }
    int   getDanoBala()      const { return danoBala; }
};

// TRAMPA_H
#endif 
