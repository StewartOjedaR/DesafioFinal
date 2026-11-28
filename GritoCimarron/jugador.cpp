#include "jugador.h"
#include "objeto.h"
#include "rehen.h"
#include "fisica.h"
#include <QKeyEvent>
#include <algorithm>
#include <cmath>

Jugador::Jugador(int saludInicial, QGraphicsItem* parent)
    : Personaje(saludInicial, parent), vidas(3) {

    setFlag(QGraphicsItem::ItemIsFocusable);
    setZValue(20);
    velocidad = 310.0;
    dano = 30;

    // Hoja de sprites del jugador (Benkos Bioho):
    // ":/imagenes/PERSONAJE.png" → 4 columnas × 1 fila, sprite de 300×400 px, escalado al 20%
    cargarHojaSprites(":/imagenes/PERSONAJE.png", 300, 400, 4, 1, 20.0f);

    // Arma inicial de Benkos (Pistola colonial con municion recargable)
    armaEquipada = new Arma("Pistola Cimarrona", 25, 14, true, this);
    armaEquipada->setVisible(false);
}

Jugador::~Jugador() {}

void Jugador::verificarColisiones() {
    // La resolucion fisica y de colisiones se centraliza en Nivel::actualizarEscena()
}

void Jugador::equiparArma(Arma* nuevaArma) {
    if (nuevaArma && nuevaArma != armaEquipada) {
        if (armaEquipada && armaEquipada->parent() == this) {
            delete armaEquipada;
        }
        armaEquipada = nuevaArma;
        armaEquipada->setParent(this);
        armaEquipada->setVisible(false);
    }
}

void Jugador::rescatar(Rehen* rehen) {
    if (rehen && !rehen->isLiberado()) {
        rehen->liberar();
    }
}

void Jugador::interactuar(Objeto* objeto) {
    if (objeto) {
        objeto->interactuar();
    }
}

bool Jugador::consumirVidaYReiniciarSalud() {
    if (vidas > 1) {
        vidas--;
        salud = saludMaxima;
        timerInvulnerable = 1.6;
        // Sigue vivo con otra vida
        return true; 
    }
    vidas = 0;
    salud = 0;
    // Game Over
    return false;
}

void Jugador::limpiarTeclas() {
    movIzquierda = false;
    movDerecha = false;
    movArriba = false;
    movAbajo = false;
    saltar = false;
}

void Jugador::setObjetivoMouse(const QPointF& posEscena) {
    objetivoMouseEscena = posEscena;
    usandoMouseAim = true;
}

void Jugador::direccionApuntado(qreal& outDx, qreal& outDy) const {
    if (modoCenital && usandoMouseAim) {
        QPointF c = centroGlobal();
        Vec2D d{objetivoMouseEscena.x() - c.x(), objetivoMouseEscena.y() - c.y()};
        if (d.lengthSq() > 4.0) {
            Vec2D n = d.normalized();
            outDx = n.x;
            outDy = n.y;
            return;
        }
    }

    if (modoCenital) {
        qreal dx = (movDerecha ? 1.0 : 0.0) - (movIzquierda ? 1.0 : 0.0);
        qreal dy = (movAbajo ? 1.0 : 0.0) - (movArriba ? 1.0 : 0.0);
        if (dx != 0.0 || dy != 0.0) {
            Vec2D n = Vec2D{dx, dy}.normalized();
            outDx = n.x;
            outDy = n.y;
            return;
        }
    }

    outDx = mirandoDerecha ? 1.0 : -1.0;
    outDy = 0.0;
}

void Jugador::actualizarTimers(qreal dt) {
    if (cooldownMelee > 0.0) {
        cooldownMelee = std::max(0.0, cooldownMelee - dt);
    }
    if (armaEquipada) {
        armaEquipada->actualizarCooldown(dt);
    }

    if (modoCenital) {
        qreal dx = (movDerecha ? 1.0 : 0.0) - (movIzquierda ? 1.0 : 0.0);
        qreal dy = (movAbajo ? 1.0 : 0.0) - (movArriba ? 1.0 : 0.0);
        if (dx != 0.0 || dy != 0.0) {
            Vec2D n = Vec2D{dx, dy}.normalized();
            ultimoAimX = n.x;
            ultimoAimY = n.y;
        }
    } else {
        ultimoAimX = mirandoDerecha ? 1.0 : -1.0;
        ultimoAimY = 0.0;
    }
}

void Jugador::atacar() {
    // Ataque de machete/grito cuerpo a cuerpo en frente de Benkos
    if (cooldownMelee <= 0.0) {
        cooldownMelee = 0.34;
        QRectF hb = hitboxGlobal();
        QRectF areaGolpe;
        if (modoCenital) {
            qreal dx = ultimoAimX;
            qreal dy = ultimoAimY;
            direccionApuntado(dx, dy);
            QPointF centro = hb.center() + QPointF(dx * 34.0, dy * 34.0);
            areaGolpe = QRectF(centro.x() - 42.0, centro.y() - 42.0, 84.0, 84.0);
        } else {
            qreal alcanceX = 62.0;
            qreal inicioX = mirandoDerecha ? hb.center().x() : (hb.center().x() - alcanceX);
            areaGolpe = QRectF(inicioX, hb.top() - 10.0, alcanceX, hb.height() + 20.0);
        }
        // Emite una senal de Qt.
        emit ataqueMeleeSolicitado(areaGolpe, dano);
    }
}

void Jugador::dispararArma(bool comoLanzable) {
    if (!armaEquipada) return;

    qreal dx = ultimoAimX;
    qreal dy = ultimoAimY;
    direccionApuntado(dx, dy);
    if (dx > 0.1) mirandoDerecha = true;
    // Ejecuta la rama alternativa.
    else if (dx < -0.1) mirandoDerecha = false;

    if (comoLanzable) {
        if (armaEquipada->lanzar()) {
            QPointF origen = centroGlobal() + QPointF(dx * 20.0, -10.0);
            // Emite una senal de Qt.
            emit disparoSolicitado(origen, dx, dy, armaEquipada->getDano() + 15, true);
        }
        return;
    }

    if (armaEquipada->disparar()) {
        QPointF origen = centroGlobal() + QPointF(dx * 24.0, 0.0);
        // Emite una senal de Qt.
        emit disparoSolicitado(origen, dx, dy, armaEquipada->getDano(), false);
    } else {
        // Sin balas: usa machete cuerpo a cuerpo automaticamente
        atacar();
    }
}

void Jugador::keyPressEvent(QKeyEvent* event) {
    if (event->isAutoRepeat()) return;
    switch (event->key()) {
    case Qt::Key_Left:
    case Qt::Key_A:
        setMoverIzquierda(true);
        usandoMouseAim = false;
        break;
    case Qt::Key_Right:
    case Qt::Key_D:
        setMoverDerecha(true);
        usandoMouseAim = false;
        break;
    case Qt::Key_Up:
    case Qt::Key_W:
        if (!modoCenital) {
            solicitarSalto();
        } else {
            setMoverArriba(true);
            usandoMouseAim = false;
        }
        break;
    case Qt::Key_Down:
    case Qt::Key_S:
        if (modoCenital) {
            setMoverAbajo(true);
            usandoMouseAim = false;
        }
        break;
    case Qt::Key_Space:
        if (!modoCenital) {
            solicitarSalto();
        } else {
            dispararArma(false);
        }
        break;
    case Qt::Key_J:
    case Qt::Key_F:
        atacar();
        dispararArma(false);
        break;
    case Qt::Key_K:
        // Lanzamiento parabolico
        dispararArma(true); 
        break;
    case Qt::Key_E:
        // Emite una senal de Qt.
        emit interaccionSolicitada();
        break;
    default:
        break;
    }
}

void Jugador::keyReleaseEvent(QKeyEvent* event) {
    if (event->isAutoRepeat()) return;

    switch (event->key()) {
    case Qt::Key_Left:
    case Qt::Key_A:
        setMoverIzquierda(false);
        break;
    case Qt::Key_Right:
    case Qt::Key_D:
        setMoverDerecha(false);
        break;
    case Qt::Key_Up:
    case Qt::Key_W:
        setMoverArriba(false);
        break;
    case Qt::Key_Down:
    case Qt::Key_S:
        setMoverAbajo(false);
        break;
    default:
        break;
    }
}
