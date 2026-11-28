#ifndef PERSONAJE_H
#define PERSONAJE_H

// Personaje es la clase base de Jugador y Enemigo.
// Hereda de QObject para poder emitir señales (signals/slots de Qt).
// Hereda de QGraphicsPixmapItem para mostrarse en la escena como imagen sprite.

#include <QObject>
#include <QGraphicsPixmapItem>
#include <QList>
#include <QRectF>
#include "hojasprites.h"

class Personaje : public QObject, public QGraphicsPixmapItem {
    // Activa las senales y ranuras de Qt en esta clase.
    Q_OBJECT

protected:
    // --- Estado de movimiento ---
    bool movIzquierda = false;
    bool movDerecha   = false;
    bool movAbajo     = false;
    bool movArriba    = false;
    bool saltar       = false;
    bool enElSuelo    = true;
    bool modoCenital  = false;
    bool mirandoDerecha = true;

    // --- Fisica del movimiento (notacion SI) ---
    // Velocidad horizontal [px/s]
    qreal vx = 0.0;
    // Velocidad vertical [px/s]
    qreal vy = 0.0;
    qreal velocidad = 290.0;
    qreal masa_kg = 70.0;
    qreal impulsoX = 0.0;
    qreal impulsoY = 0.0;

    // --- Modificadores temporales ---
    qreal factorVelocidad = 1.0;
    qreal timerFactorVelocidad = 0.0;
    qreal timerInvulnerable = 0.0;

    // --- Salud y daño ---
    int salud = 100;
    int saludMaxima = 100;
    int dano = 20;

    // --- Animacion con HojaSprites ---
    // CONVENCION RECOMENDADA para tu hoja (adaptala a tu PNG real):
    //   Fila 0 = Idle / Quieto
    //   Fila 1 = Caminar / Correr
    //   Fila 2 = Saltar (subiendo, vy < 0)
    //   Fila 3 = Caer (bajando, vy >= 0)
    //   Fila 4 = Atacar / Golpe
    // Si la hoja tiene menos filas, el codigo hace clamp a la ultima
    // disponible y el salto queda como pose fija, no como ciclo de caminar.
    // Configuralo con setFilasAnimacion() en el constructor de cada subclase.
    HojaSprites hoja;
    int filaAnimacion  = 0;
    int frameActual    = 0;
    int contadorFrames = 0;
    int velocidadAnimacion = 6;

    // Filas configurables (por defecto 0/1/2/3)
    int filaIdle    = 0;
    int filaCaminar = 1;
    int filaSaltar  = 2;
    int filaCaer    = 3;

    // Animacion forzada (ataque, golpe, etc.): tiene prioridad sobre
    // la animacion automatica por fisica. Cuando termina, vuelve al auto.
    int filaForzada = -1;
    int ticksFilaForzada = 0;

public:
    explicit Personaje(int saludInicial, QGraphicsItem* parent = nullptr);
    virtual ~Personaje();

    // --- Salud ---
    virtual void recibirDano(int cantidad);
    void curar(int cantidad);
    int  getSalud() const;
    int  getSaludMaxima() const;
    bool estaVivo() const;
    bool estaInvulnerable() const;

    // --- Carga de sprites ---
    void cargarHojaSprites(const QString& ruta,
                           int anchoFrame, int altoFrame,
                           int columnas, int filas,
                           float escala = 100.0f);

    // Dice que fila es cada estado. Llamalo despues de cargarHojaSprites().
    // Ej: setFilasAnimacion(0, 1, 2, 3);  // idle, caminar, saltar, caer
    // Declara o define la funcion setFilasAnimacion.
    void setFilasAnimacion(int idle, int caminar, int saltar, int caer);

    // Fuerza una fila por N ticks (ej. ataque). Mientras dure, la
    // animacion automatica NO la pisa. Es lo que debes usar en atacar().
    void forzarAnimacion(int fila, int duracionTicks = 12);
    void cancelarAnimacionForzada();

    // Compatibilidad: antes setFilaAnimacion() era pisado al siguiente
    // frame por actualizarAnimacion(). Ahora equivale a forzarla 10 ticks
    // y resetear el frame, para que si se vea.
    void setFilaAnimacion(int fila);

    // --- Control de movimiento ---
    void setMoverIzquierda(bool activo);
    void setMoverDerecha(bool activo);
    void setMoverArriba(bool activo);
    void setMoverAbajo(bool activo);
    void solicitarSalto();

    bool getMoverIzquierda() const;
    bool getMoverDerecha()   const;
    bool getMoverArriba()    const;
    bool getMoverAbajo()     const;

    // --- Getters/setters fisicos ---
    qreal getVx() const;
    qreal getVy() const;
    qreal getVelocidad() const;
    void setVx(qreal valor);
    void setVy(qreal valor);
    void setVelocidad(qreal valor);

    // --- Estado ---
    void setModoCenital(bool activo);
    bool isModoCenital()    const;
    bool isEnElSuelo()      const;
    bool isMirandoDerecha() const;
    void setMirandoDerecha(bool derecha);

    void aplicarImpulso(qreal Jx_sobre_m, qreal Jy_sobre_m);
    void aplicarModificadorVelocidad(qreal factor, qreal duracionSeg);
    qreal getFactorVelocidad() const;

    QRectF hitboxGlobal() const;
    QPointF centroGlobal() const;

    virtual void atacar() = 0;
    virtual void actualizarPosicion();
    virtual void actualizarFisica(qreal dt,
                                  const QList<QRectF>& colisionadores,
                                  qreal anchoMundo, qreal altoMundo);
    virtual void actualizarAnimacion();
};

// ARMA_H
#endif