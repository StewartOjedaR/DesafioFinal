#ifndef JUGADOR_H
#define JUGADOR_H

#include "personaje.h"
#include "arma.h"
#include <QKeyEvent>
#include <QPointF>

// Declara la clase Objeto.
class Objeto;
// Declara la clase Rehen.
class Rehen;

// Declara la clase Jugador.
class Jugador : public Personaje {
    // Activa las senales y ranuras de Qt en esta clase.
    Q_OBJECT

private:
    int vidas = 3;
    Arma* armaEquipada = nullptr;
    qreal cooldownMelee = 0.0;
    qreal ultimoAimX = 1.0;
    qreal ultimoAimY = 0.0;
    bool usandoMouseAim = false;
    QPointF objetivoMouseEscena;

public:
    explicit Jugador(int saludInicial = 100, QGraphicsItem* parent = nullptr);
    virtual ~Jugador();

    void atacar() override;
    void dispararArma(bool comoLanzable = false);
    void actualizarTimers(qreal dt);
    void verificarColisiones();

    void equiparArma(Arma* nuevaArma);
    Arma* getArmaEquipada() const { return armaEquipada; }

    void rescatar(Rehen* rehen);
    void interactuar(Objeto* objeto);

    int getVidas() const { return vidas; }
    void setVidas(int v) { vidas = v; }
    bool consumirVidaYReiniciarSalud();
    void limpiarTeclas();

    void setObjetivoMouse(const QPointF& posEscena);
    void direccionApuntado(qreal& outDx, qreal& outDy) const;

    void keyPressEvent(QKeyEvent* event) override;
    void keyReleaseEvent(QKeyEvent* event) override;

signals:
    void disparoSolicitado(QPointF origen, qreal dirX, qreal dirY, int dano, bool lanzable);
    void ataqueMeleeSolicitado(QRectF areaGolpe, int dano);
    void interaccionSolicitada();
};

// JUGADOR_H
#endif 
