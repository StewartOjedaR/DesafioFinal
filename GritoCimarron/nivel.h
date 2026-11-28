#ifndef NIVEL_H
#define NIVEL_H

#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include <QGraphicsTextItem>
#include <QGraphicsLineItem>
#include <QList>
#include <QRectF>
#include "enemigo.h"
#include "jugador.h"
#include "arma.h"
#include "rehen.h"
#include "objeto.h"
#include "mejora.h"
#include "jaula.h"
#include "proyectil.h"
#include "escombro.h"
#include "trampa.h"

class Nivel : public QGraphicsScene {
    // Activa las senales y ranuras de Qt en esta clase.
    Q_OBJECT

public:
    explicit Nivel(QObject* parent = nullptr);
    virtual ~Nivel();

    void cargarNivel(int numNivel);
    void cargarNivel(); 
    void limpiarNivel();

    void actualizarEscena(qreal dt = 0.016);
    void actualizarScroll(float posicionJugadorX);
    void eliminarEnemigo(Enemigo* enemigo);

    QGraphicsScene* getEscena();
    Jugador* getJugador() const { return jugador; }
    int getNumeroNivel() const { return numeroNivel; }
    qreal getAnchoMundo() const { return anchoMundo; }
    qreal getAltoMundo() const { return altoMundo; }
    float getLimiteScrollX() const { return limiteScrollX; }

    qreal getTiempoRestante() const { return tiempoRestante; }
    int getRehenesLiberados() const;
    int getTotalRehenes() const { return rehenes.size(); }
    int getEnemigosRestantes() const { return enemigos.size(); }
    QString getMensajeEstado() const { return mensajeEstado; }
    bool isMetaAbierta() const;

signals:
    void puntosGanados(int puntos, QString motivo);
    void nivelCompletado(int nivelTerminado, int tiempoRestanteSeg);
    void gameOverSolicitado(QString razon);

private slots:
    void onJugadorDisparo(QPointF origen, qreal dirX, qreal dirY, int dano, bool lanzable);
    void onJugadorAtaqueMelee(QRectF areaGolpe, int dano);
    void onJugadorInteractuar();
    void onEnemigoDisparo(QPointF origen, qreal dirX, qreal dirY, int dano);

private:
    int numeroNivel = 1;
    float limiteScrollX = 0.0f;
    qreal anchoMundo = 9000.0;
    qreal altoMundo = 660.0;
    qreal tiempoRestante = 90.0;
    QString mensajeEstado;
    qreal timerMensajeEstado = 0.0;

    Jugador* jugador = nullptr;
    QList<Enemigo*> enemigos;
    QList<Objeto*> objetos;
    QList<Arma*> armas;
    QList<Rehen*> rehenes;
    QList<Jaula*> jaulas;
    QList<Mejora*> mejoras;
    QList<Proyectil*> proyectiles;
    QList<Escombro*> escombros;
    QList<PenduloPuas*> pendulos;
    QList<QGraphicsLineItem*> cuerdasPendulo;  
    QList<Canion*> caniones;
    QList<QRectF> colisionadores;

    // Elementos visuales auxiliares de escena
    QGraphicsRectItem* itemMeta = nullptr;
    QGraphicsTextItem* textoMeta = nullptr;
    QGraphicsRectItem* efectoMelee = nullptr;
    qreal timerEfectoMelee = 0.0;
    QRectF zonaMeta;

    // Barras de vida sobre enemigos
    struct BarraEnemigo {
        Enemigo* enemigo = nullptr;
        QGraphicsRectItem* fondo = nullptr;
        QGraphicsRectItem* relleno = nullptr;
        QGraphicsTextItem* etiqueta = nullptr;
    };
    QList<BarraEnemigo> barrasEnemigos;

    void construirNivel1();
    void construirNivel2();
    void agregarPlataformaOMuro(const QRectF& rect, bool esMuro);
    void crearBarraEnemigo(Enemigo* e);
    void actualizarBarrasEnemigos();
    void lanzarEscombrosParabolicos(const QPointF& origen);
    void mostrarEstado(const QString& msg, qreal duracion = 2.5);
    void resolverColisionesProyectiles();
    void verificarCondicionMeta();
};

// NIVEL_H
#endif 
