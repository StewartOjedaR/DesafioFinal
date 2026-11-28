#include "nivel.h"
#include "fisica.h"
#include <QGraphicsPixmapItem>
#include <QBrush>
#include <QPen>
#include <QFont>
#include <algorithm>
#include <cmath>

Nivel::Nivel(QObject* parent)
    : QGraphicsScene(parent) {
}

Nivel::~Nivel() {
    limpiarNivel();
}

QGraphicsScene* Nivel::getEscena() {
    return this;
}

void Nivel::limpiarNivel() {
    enemigos.clear();
    objetos.clear();
    armas.clear();
    rehenes.clear();
    jaulas.clear();
    mejoras.clear();
    proyectiles.clear();
    escombros.clear();
    pendulos.clear();
    cuerdasPendulo.clear();
    caniones.clear();
    colisionadores.clear();
    barrasEnemigos.clear();

    jugador = nullptr;
    itemMeta = nullptr;
    textoMeta = nullptr;
    efectoMelee = nullptr;

    clear();
}

void Nivel::cargarNivel() {
    cargarNivel(numeroNivel);
}

void Nivel::cargarNivel(int numNivel) {
    limpiarNivel();
    numeroNivel = numNivel;
    mensajeEstado.clear();
    timerMensajeEstado = 0.0;

    if (numeroNivel == 1) {
        construirNivel1();
    } else {
        construirNivel2();
    }
}

/*void Nivel::agregarPlataformaOMuro(const QRectF& rect, const QColor& colorRelleno, const QColor& colorBorde) {
    // Continua la definicion de esta instruccion.
    colisionadores.append(rect);
    // Declara o define la funcion addRect.
    auto* item = addRect(rect, QPen(colorBorde, 3), QBrush(colorRelleno));
    // Continua la definicion de esta instruccion.
    item->setZValue(5);
// Cierra el bloque anterior.
}*/
void Nivel::agregarPlataformaOMuro(const QRectF& rect, bool esMuro) {
    colisionadores.append(rect);

    QString rutaSprite;
    if (esMuro) {
        rutaSprite = ":/imagenes/muro.png";       
    } else {
        rutaSprite = ":/imagenes/plataforma.png"; 
    }

    QPixmap sprite(rutaSprite);
    QPixmap spriteEscalado = sprite.scaled(static_cast<int>(rect.width()),
                                           static_cast<int>(rect.height()),
                                           Qt::IgnoreAspectRatio,
                                           Qt::SmoothTransformation);

    auto* item = addPixmap(spriteEscalado);
    item->setPos(rect.topLeft());
    item->setZValue(5);
}
void Nivel::crearBarraEnemigo(Enemigo* e) {
    BarraEnemigo b;
    b.enemigo = e;
    b.fondo = addRect(0, 0, 46, 6, QPen(Qt::black, 1), QBrush(QColor(40, 40, 40)));
    b.relleno = addRect(0, 0, 46, 6, Qt::NoPen,
                        QBrush(e->getTipoIA() == 3 ? QColor(180, 70, 255) : QColor(225, 45, 45)));
    b.fondo->setZValue(25);
    b.relleno->setZValue(26);

    if (e->getTipoIA() == 3) {
        b.etiqueta = addText("RASTREADOR IA", QFont("Arial", 8, QFont::Bold));
        b.etiqueta->setDefaultTextColor(QColor(255, 210, 75));
        b.etiqueta->setZValue(27);
    }
    barrasEnemigos.append(b);
}

void Nivel::actualizarBarrasEnemigos() {
    // Recorre los elementos indicados.
    for (int i = barrasEnemigos.size() - 1; i >= 0; --i) {
        BarraEnemigo& b = barrasEnemigos[i];
        if (!b.enemigo || !enemigos.contains(b.enemigo)) {
            if (b.fondo) { removeItem(b.fondo); delete b.fondo; }
            if (b.relleno) { removeItem(b.relleno); delete b.relleno; }
            if (b.etiqueta) { removeItem(b.etiqueta); delete b.etiqueta; }
            barrasEnemigos.removeAt(i);
            continue;
        }
        QRectF r = b.enemigo->sceneBoundingRect();
        qreal bx = r.center().x() - 23.0;
        qreal by = r.top() - 10.0;
        qreal pct = static_cast<qreal>(b.enemigo->getSalud()) /
                    std::max(1, b.enemigo->getSaludMaxima());
        b.fondo->setRect(bx, by, 46.0, 6.0);
        b.relleno->setRect(bx, by, 46.0 * std::clamp(pct, 0.0, 1.0), 6.0);
        if (b.etiqueta) {
            int pctAprend = static_cast<int>(b.enemigo->getNivelAprendizaje() * 100.0);
            b.etiqueta->setPlainText(QString("RASTREADOR IA (%1%)").arg(pctAprend));
            b.etiqueta->setPos(r.center().x() - 56.0, by - 18.0);
        }
    }
}

void Nivel::construirNivel1() {
    anchoMundo = 9000.0;
    altoMundo = 660.0;
    limiteScrollX = static_cast<float>(anchoMundo -9000.0);
    tiempoRestante = 10000.0;

    setSceneRect(0, 0, anchoMundo, altoMundo);
    // Fondo del Nivel 1 desde recursos
    QPixmap fondoImg(":/imagenes/FONDO1.png");
    if (!fondoImg.isNull()) {
        auto* fondo = addPixmap(fondoImg.scaled(static_cast<int>(anchoMundo),
                                                static_cast<int>(altoMundo),
                                                Qt::KeepAspectRatio,
                                                Qt::SmoothTransformation));
        fondo->setZValue(0);
    } else {
        setBackgroundBrush(QColor(42, 62, 118));
    }

    // Suelo principal y plataformas de madera de la hacienda
    agregarPlataformaOMuro(QRectF(0, 610, anchoMundo, 110),true);
    agregarPlataformaOMuro(QRectF(330, 490, 230, 24),false);
    agregarPlataformaOMuro(QRectF(720, 385, 250, 24),true);
    agregarPlataformaOMuro(QRectF(1180, 485, 240, 24),true);
    agregarPlataformaOMuro(QRectF(1620, 375, 270, 24),true);
    agregarPlataformaOMuro(QRectF(2040, 485, 240, 24),false);

    // Jugador Benkos Bioho (Vista Lateral con gravedad y salto)
    jugador = new Jugador(100);
    jugador->setModoCenital(false);
    jugador->setPos(90, 520);
    addItem(jugador);

    // Conecta una senal con su ranura.
    connect(jugador, &Jugador::disparoSolicitado, this, &Nivel::onJugadorDisparo);
    connect(jugador, &Jugador::ataqueMeleeSolicitado, this, &Nivel::onJugadorAtaqueMelee);
    connect(jugador, &Jugador::interaccionSolicitada, this, &Nivel::onJugadorInteractuar);

    // 4 Jaulas destructibles con Rehenes dentro (al romperse proyectan escombros parabolicos)
    QList<QPointF> posJaulas = {
        QPointF(405, 398),
        QPointF(940, 518),
        QPointF(1710, 283),
        QPointF(2280, 518)
    };
    // Recorre los elementos indicados.
    for (const QPointF& pos : posJaulas) {
        auto* r = new Rehen(500);
        r->setPos(pos.x() + 22, pos.y() + 36);
        rehenes.append(r);
        objetos.append(r);
        addItem(r);

        auto* j = new Jaula(r, 60);
        j->setPos(pos);
        jaulas.append(j);
        objetos.append(j);
        addItem(j);
    }

    // 5 Guardias menores patrullando la hacienda
    struct DefGuardia { qreal x; qreal y; float xMin; float xMax; };
    QList<DefGuardia> guardias = {
        {480, 546, 360, 680},
        {790, 321, 720, 900},
        {1260, 546, 1080, 1460},
        {1700, 311, 1620, 1820},
        {2100, 546, 1950, 2480}
    };
    // Recorre los elementos indicados.
    for (const auto& g : guardias) {
        auto* e = new Enemigo(50, g.xMin, g.xMax, 1);
        e->setModoCenital(false);
        e->setPos(g.x, g.y);
        enemigos.append(e);
        addItem(e);
        crearBarraEnemigo(e);
        connect(e, &Enemigo::disparoEnemigo, this, &Nivel::onEnemigoDisparo);
    }

    // Mejoras en el camino
    auto* m1 = new Mejora(Mejora::MUNICION, 8);
    m1->setPosicionBase(820, 341);
    mejoras.append(m1); objetos.append(m1); addItem(m1);

    auto* m2 = new Mejora(Mejora::SALUD, 35);
    m2->setPosicionBase(1280, 441);
    mejoras.append(m2); objetos.append(m2); addItem(m2);

    auto* m3 = new Mejora(Mejora::VELOCIDAD, 1);
    m3->setPosicionBase(2120, 441);
    mejoras.append(m3); objetos.append(m3); addItem(m3);

    // Zona de salida al extremo derecho
    zonaMeta = QRectF(2640, 450, 110, 160);
    itemMeta = addRect(zonaMeta, QPen(Qt::black, 3), QBrush(QColor(210, 60, 45, 175)));
    itemMeta->setZValue(6);
    textoMeta = addText("BLOQUEADO\nRompe jaulas", QFont("Arial", 10, QFont::Bold));
    textoMeta->setDefaultTextColor(Qt::white);
    textoMeta->setPos(zonaMeta.left() + 6, zonaMeta.top() - 46);
    textoMeta->setZValue(25);

    mostrarEstado("NIVEL 1: ¡Destruye las 4 jaulas y escapa a la derecha antes que acabe el tiempo!", 4.0);
}

void Nivel::construirNivel2() {
    anchoMundo = 1600.0;
    altoMundo = 1050.0;
    limiteScrollX = static_cast<float>(anchoMundo - 1280.0);
    // Nivel 2 es supervivencia y combate hacia Palenque
    tiempoRestante = 0.0; 

    setSceneRect(0, 0, anchoMundo, altoMundo);

    // Fondo del Nivel 2 (carga la imagen del usuario o usa color base de fortaleza)
    QPixmap fondoImg("sprites/fondo_nivel2.png");
    if (!fondoImg.isNull()) {
        auto* fondo = addPixmap(fondoImg.scaled(static_cast<int>(anchoMundo),
                                                static_cast<int>(altoMundo),
                                                Qt::IgnoreAspectRatio,
                                                Qt::SmoothTransformation));
        fondo->setZValue(0);
    } else {
        setBackgroundBrush(QColor(56, 60, 68));
    }

    // Muros de piedra de la fortaleza (superficies para colisiones elasticas de balas de cañon)
    QColor piedra(92, 96, 105);
    QColor borde(30, 32, 36);
    agregarPlataformaOMuro(QRectF(0, 0, anchoMundo, 30),true);
    agregarPlataformaOMuro(QRectF(0, altoMundo - 30, anchoMundo, 30),true);
    agregarPlataformaOMuro(QRectF(310, 140, 50, 260),false);
    agregarPlataformaOMuro(QRectF(310, 620, 50, 260),true);
    agregarPlataformaOMuro(QRectF(680, 320, 55, 380), true);
    agregarPlataformaOMuro(QRectF(1040, 140, 50, 240),true);
    agregarPlataformaOMuro(QRectF(1040, 660, 50, 240),true);
    agregarPlataformaOMuro(QRectF(1340, 240, 45, 190),true);
    agregarPlataformaOMuro(QRectF(1340, 620, 45, 190), true);

    // Jugador Benkos Bioho en vista cenital
    jugador = new Jugador(120);
    jugador->setModoCenital(true);
    jugador->setVelocidad(320.0);
    jugador->setPos(90, 495);
    if (jugador->getArmaEquipada()) {
        jugador->getArmaEquipada()->recargar(14);
    }
    addItem(jugador);

    // Conecta una senal con su ranura.
    connect(jugador, &Jugador::disparoSolicitado, this, &Nivel::onJugadorDisparo);
    // Conecta una senal con su ranura.
    connect(jugador, &Jugador::ataqueMeleeSolicitado, this, &Nivel::onJugadorAtaqueMelee);
    // Conecta una senal con su ranura.
    connect(jugador, &Jugador::interaccionSolicitada, this, &Nivel::onJugadorInteractuar);

    // Trampas de Pendulos con Puas (Movimiento Oscilatorio)
    // Para cada pendulo tambien se crea una QGraphicsLineItem visible como cuerda.
    // QGraphicsLineItem esta justificado: la cuerda es una linea geometrica
    // entre el pivote y la bola, no tiene sprite propio.
    struct DefPendulo { qreal px; qreal py; qreal L; qreal theta0; };
    QList<DefPendulo> defPendulos = {
        {510.0, 130.0, 165.0, 1.05},
        {880.0, 450.0, 175.0, -1.15},
        {1210.0, 340.0, 165.0, 1.10}
    };
    // Recorre los elementos indicados.
    for (const auto& dp : defPendulos) {
        auto* p = new PenduloPuas(dp.px, dp.py, dp.L, dp.theta0, 25);
        pendulos.append(p);
        addItem(p);
        auto* cuerda = addLine(dp.px, dp.py, dp.px, dp.py + dp.L,
                               QPen(QColor(55, 58, 64), 5, Qt::SolidLine, Qt::RoundCap));
        cuerda->setZValue(15);
        cuerdasPendulo.append(cuerda);
    }

    // Cañones españoles disparando balas con colisiones elasticas
    caniones.append(new Canion(560, 55, 0.35, 0.94, 2.5, 350.0));
    caniones.append(new Canion(560, 945, 0.35, -0.94, 2.7, 350.0));
    caniones.append(new Canion(1250, 75, -0.75, 0.66, 2.4, 370.0));
    caniones.append(new Canion(1250, 930, -0.75, -0.66, 2.6, 370.0));
    for (Canion* c : caniones) {
        addItem(c);
    }

    // Ruta / Puerta de escape hacia Palenque
    zonaMeta = QRectF(1480, 440, 100, 170);
    itemMeta = addRect(zonaMeta, QPen(Qt::black, 3), QBrush(QColor(210, 60, 45, 175)));
    itemMeta->setZValue(6);
    textoMeta = addText("PALENQUE\nDerrota guardia", QFont("Arial", 10, QFont::Bold));
    textoMeta->setDefaultTextColor(Qt::white);
    textoMeta->setPos(zonaMeta.left() - 12, zonaMeta.top() - 48);
    textoMeta->setZValue(25);

    // Horda de la guardia española + Soldado Rastreador inteligente
    auto* gPatrulla = new Enemigo(60, 420, 610, 1);
    gPatrulla->setModoCenital(true);
    gPatrulla->setPos(480, 500);
    enemigos.append(gPatrulla); addItem(gPatrulla); crearBarraEnemigo(gPatrulla);
    // Conecta una senal con su ranura.
    connect(gPatrulla, &Enemigo::disparoEnemigo, this, &Nivel::onEnemigoDisparo);

    QList<QPointF> posGuardias = {
        QPointF(540, 220),
        QPointF(540, 790),
        QPointF(940, 230),
        QPointF(940, 810)
    };
    // Recorre los elementos indicados.
    for (const QPointF& pos : posGuardias) {
        auto* g = new Enemigo(70, 0, static_cast<float>(anchoMundo), 2);
        g->setModoCenital(true);
        g->setPos(pos);
        enemigos.append(g);
        addItem(g);
        crearBarraEnemigo(g);
        // Conecta una senal con su ranura.
        connect(g, &Enemigo::disparoEnemigo, this, &Nivel::onEnemigoDisparo);
    }

    // Soldado Rastreador (Agente Inteligente con aprendizaje para acorralar)
    auto* rastreador = new Enemigo(140, 0, static_cast<float>(anchoMundo), 3);
    rastreador->setModoCenital(true);
    rastreador->setPos(1180, 500);
    enemigos.append(rastreador);
    addItem(rastreador);
    crearBarraEnemigo(rastreador);
    // Conecta una senal con su ranura.
    connect(rastreador, &Enemigo::disparoEnemigo, this, &Nivel::onEnemigoDisparo);

    // Mejoras en la arena
    auto* m1 = new Mejora(Mejora::MUNICION, 10);
    m1->setPosicionBase(450, 110);
    mejoras.append(m1); objetos.append(m1); addItem(m1);

    auto* m2 = new Mejora(Mejora::SALUD, 45);
    m2->setPosicionBase(820, 510);
    mejoras.append(m2); objetos.append(m2); addItem(m2);

    auto* m3 = new Mejora(Mejora::VELOCIDAD, 1);
    m3->setPosicionBase(820, 880);
    mejoras.append(m3); objetos.append(m3); addItem(m3);

    auto* m4 = new Mejora(Mejora::MUNICION, 10);
    m4->setPosicionBase(1180, 120);
    mejoras.append(m4); objetos.append(m4); addItem(m4);

    mostrarEstado("NIVEL 2: ¡Evade péndulos y balas rebotantes, vence a la guardia y abre paso a Palenque!", 4.5);
}

void Nivel::lanzarEscombrosParabolicos(const QPointF& origen) {
    // Proyecta 6 escombros y cadenas con angulos y rapideces variadas (Movimiento Parabolico)
    QList<qreal> angulos = {48.0, 68.0, 82.0, 98.0, 115.0, 132.0};
    QList<qreal> rapideces = {390.0, 480.0, 540.0, 520.0, 470.0, 380.0};
    // Recorre los elementos indicados.
    for (int i = 0; i < angulos.size(); ++i) {
        auto* esc = new Escombro(origen.x(), origen.y(), rapideces[i], angulos[i], i);
        escombros.append(esc);
        addItem(esc);
    }
}void Nivel::mostrarEstado(const QString& msg, qreal duracion) {
    mensajeEstado = msg;
    timerMensajeEstado = duracion;
}

int Nivel::getRehenesLiberados() const {
    int count = 0;
    // Recorre los elementos indicados.
    for (Rehen* r : rehenes) {
        if (r && r->isLiberado()) count++;
    }
    return count;
}

bool Nivel::isMetaAbierta() const {
    if (numeroNivel == 1) {
        return getRehenesLiberados() >= rehenes.size();
    }
    return enemigos.isEmpty();
}

void Nivel::eliminarEnemigo(Enemigo* enemigo) {
    if (!enemigo) return;
    enemigos.removeOne(enemigo);
    removeItem(enemigo);
    delete enemigo;
}

void Nivel::actualizarScroll(float posicionJugadorX) {
    // Referencia directa al calculo de scroll en la ventana de 1280 px
    // Declara o define la funcion Q_UNUSED.
    Q_UNUSED(posicionJugadorX);
}

void Nivel::onJugadorDisparo(QPointF origen, qreal dirX, qreal dirY, int dano, bool lanzable) {
    // Velocidad horizontal [px/s]
    qreal vx = 0.0;
    // Velocidad vertical [px/s]
    qreal vy = 0.0;
    Proyectil::Tipo tipo = Proyectil::BALA_JUGADOR;

    if (lanzable) {
        tipo = Proyectil::ARMA_LANZABLE;
        qreal theta0_deg = (dirX >= 0.0) ? 48.0 : 132.0;
        Fisica::descomponerTiroParabolico(520.0, theta0_deg, vx, vy);
        if (jugador && jugador->isModoCenital()) {
            vx = dirX * 440.0;
            vy = dirY * 440.0 - 180.0;
        }
    } else {
        Vec2D d = Vec2D{dirX, dirY}.normalized();
        vx = d.x * 640.0;
        vy = d.y * 640.0;
    }

    auto* p = new Proyectil(tipo, origen.x(), origen.y(), vx, vy, dano);
    proyectiles.append(p);
    addItem(p);
}

void Nivel::onJugadorAtaqueMelee(QRectF areaGolpe, int dano) {
    // Efecto visual del machete / grito cimarron
    if (efectoMelee) {
        removeItem(efectoMelee);
        delete efectoMelee;
        efectoMelee = nullptr;
    }
    efectoMelee = addRect(areaGolpe, QPen(QColor(255, 225, 70), 3), QBrush(QColor(255, 220, 60, 90)));
    efectoMelee->setZValue(22);
    timerEfectoMelee = 0.14;

    // 1) Golpear jaulas en Nivel 1
    // Recorre los elementos indicados.
    for (Jaula* j : jaulas) {
        if (j && !j->isDestruida() && areaGolpe.intersects(j->sceneBoundingRect())) {
            if (j->recibirGolpe(dano)) {
                lanzarEscombrosParabolicos(j->sceneBoundingRect().center());
                // Emite una senal de Qt.
                emit puntosGanados(j->getRehen() ? j->getRehen()->getPuntosRecompensa() : 500,
                                   "¡Hermano liberado!");
                mostrarEstado("¡Jaula destruida! ¡Esquiva los escombros!", 2.5);
            }
        }
    }

    // 2) Golpear enemigos cercanos
    QList<Enemigo*> copia = enemigos;
    // Recorre los elementos indicados.
    for (Enemigo* e : copia) {
        if (e && areaGolpe.intersects(e->hitboxGlobal())) {
            e->recibirDano(dano);
            QPointF dir = e->centroGlobal() - jugador->centroGlobal();
            Vec2D imp = Vec2D{dir.x(), dir.y()}.normalized() * 240.0;
            e->aplicarImpulso(imp.x, jugador->isModoCenital() ? imp.y : -120.0);
            if (!e->estaVivo()) {
                int pts = e->getPuntosRecompensa();
                eliminarEnemigo(e);
                // Emite una senal de Qt.
                emit puntosGanados(pts, "Guardia derrotado");
            }
        }
    }
}

void Nivel::onJugadorInteractuar() {
    if (!jugador) return;
    QRectF rango = jugador->hitboxGlobal().adjusted(-25, -25, 25, 25);

    // Recorre los elementos indicados.
    for (Jaula* j : jaulas) {
        if (j && !j->isDestruida() && rango.intersects(j->sceneBoundingRect())) {
            if (j->recibirGolpe(35)) {
                lanzarEscombrosParabolicos(j->sceneBoundingRect().center());
                // Emite una senal de Qt.
                emit puntosGanados(500, "¡Hermano liberado!");
            }
        }
    }
    // Recorre los elementos indicados.
    for (Mejora* m : mejoras) {
        if (m && !m->isRecogida() && rango.intersects(m->sceneBoundingRect())) {
            m->aplicarA(jugador);
            // Emite una senal de Qt.
            emit puntosGanados(150, "Mejora recogida");
        }
    }
}

// Continua la definicion de esta instruccion.
void Nivel::onEnemigoDisparo(QPointF origen, qreal dirX, qreal dirY, int dano) {
    // Declara o inicializa una variable.
    Vec2D d = Vec2D{dirX, dirY}.normalized();
    // Declara o define la funcion Proyectil.
    auto* p = new Proyectil(Proyectil::BALA_ENEMIGO, origen.x(), origen.y(),
                            // Continua la definicion de esta instruccion.
                            d.x * 380.0, d.y * 380.0, dano);
    // Continua la definicion de esta instruccion.
    proyectiles.append(p);
    // Declara o define la funcion addItem.
    addItem(p);
// Cierra el bloque anterior.
}

// Continua la definicion de esta instruccion.
void Nivel::resolverColisionesProyectiles() {
    // 1. Colisiones elasticas entre balas de cañon (conservacion de momentum y energia)
    // Recorre los elementos indicados.
    for (int i = 0; i < proyectiles.size(); ++i) {
        // Declara o inicializa una variable.
        Proyectil* p1 = proyectiles[i];
        // Comprueba una condicion antes de continuar.
        if (!p1 || !p1->isActivo() || !p1->esElastico()) continue;

        // Recorre los elementos indicados.
        for (int j = i + 1; j < proyectiles.size(); ++j) {
            // Declara o inicializa una variable.
            Proyectil* p2 = proyectiles[j];
            // Comprueba una condicion antes de continuar.
            if (!p2 || !p2->isActivo() || !p2->esElastico()) continue;

            // Declara o inicializa una variable.
            qreal x1 = p1->getCx(), y1 = p1->getCy(), vx1 = p1->getVx(), vy1 = p1->getVy();
            // Declara o inicializa una variable.
            qreal x2 = p2->getCx(), y2 = p2->getCy(), vx2 = p2->getVx(), vy2 = p2->getVy();

            // Comprueba una condicion antes de continuar.
            if (Fisica::colisionElasticaEsferas(
                    // Continua la definicion de esta instruccion.
                    x1, y1, p1->getRadio(), p1->getMasa(), vx1, vy1,
                    // Continua la definicion de esta instruccion.
                    x2, y2, p2->getRadio(), p2->getMasa(), vx2, vy2, 1.0)) {
                // Continua la definicion de esta instruccion.
                p1->setEstadoFisico(x1, y1, vx1, vy1);
                // Continua la definicion de esta instruccion.
                p2->setEstadoFisico(x2, y2, vx2, vy2);
            // Cierra el bloque anterior.
            }
        // Cierra el bloque anterior.
        }
    // Cierra el bloque anterior.
    }

    // 2. Impactos de proyectiles contra jaulas, enemigos y jugador
    // Recorre los elementos indicados.
    for (Proyectil* p : proyectiles) {
        // Comprueba una condicion antes de continuar.
        if (!p || !p->isActivo()) continue;
        // Declara o define la funcion rProj.
        QRectF rProj(p->getCx() - p->getRadio(), p->getCy() - p->getRadio(),
                     // Continua la definicion de esta instruccion.
                     p->getRadio() * 2.0, p->getRadio() * 2.0);

        // Comprueba una condicion antes de continuar.
        if (p->esDelJugador()) {
            // Golpear jaulas
            // Recorre los elementos indicados.
            for (Jaula* j : jaulas) {
                // Comprueba una condicion antes de continuar.
                if (j && !j->isDestruida() && rProj.intersects(j->sceneBoundingRect())) {
                    // Continua la definicion de esta instruccion.
                    p->desactivar();
                    // Comprueba una condicion antes de continuar.
                    if (j->recibirGolpe(p->getDano())) {
                        // Declara o define la funcion lanzarEscombrosParabolicos.
                        lanzarEscombrosParabolicos(j->sceneBoundingRect().center());
                        // Emite una senal de Qt.
                        emit puntosGanados(500, "¡Hermano liberado!");
                        // Declara o define la funcion mostrarEstado.
                        mostrarEstado("¡Jaula destruida! ¡Esquiva los escombros!", 2.5);
                    // Cierra el bloque anterior.
                    }
                    // Continua la definicion de esta instruccion.
                    break;
                // Cierra el bloque anterior.
                }
            // Cierra el bloque anterior.
            }
            // Comprueba una condicion antes de continuar.
            if (!p->isActivo()) continue;

            // Golpear enemigos
            // Declara o inicializa una variable.
            QList<Enemigo*> copia = enemigos;
            // Recorre los elementos indicados.
            for (Enemigo* e : copia) {
                // Comprueba una condicion antes de continuar.
                if (e && rProj.intersects(e->hitboxGlobal())) {
                    // Continua la definicion de esta instruccion.
                    e->recibirDano(p->getDano());
                    // Continua la definicion de esta instruccion.
                    p->desactivar();
                    // Comprueba una condicion antes de continuar.
                    if (!e->estaVivo()) {
                        // Declara o inicializa una variable.
                        int pts = e->getPuntosRecompensa();
                        // Declara o define la funcion eliminarEnemigo.
                        eliminarEnemigo(e);
                        // Emite una senal de Qt.
                        emit puntosGanados(pts, "Guardia derrotado");
                    // Cierra el bloque anterior.
                    }
                    // Continua la definicion de esta instruccion.
                    break;
                // Cierra el bloque anterior.
                }
            // Cierra el bloque anterior.
            }
        // Cierra el bloque anterior.
        } else if (jugador && jugador->estaVivo()) {
            // Proyectil enemigo o bala de cañon contra el jugador
            // Comprueba una condicion antes de continuar.
            if (rProj.intersects(jugador->hitboxGlobal())) {
                // Continua la definicion de esta instruccion.
                jugador->recibirDano(p->getDano());
                // Declara o inicializa una variable.
                Vec2D imp = Vec2D{p->getVx(), p->getVy()}.normalized() * 220.0;
                // Continua la definicion de esta instruccion.
                jugador->aplicarImpulso(imp.x, jugador->isModoCenital() ? imp.y : -90.0);
                // Continua la definicion de esta instruccion.
                p->desactivar();
            // Cierra el bloque anterior.
            }
        // Cierra el bloque anterior.
        }
    // Cierra el bloque anterior.
    }

    // Limpiar proyectiles inactivos
    // Recorre los elementos indicados.
    for (int i = proyectiles.size() - 1; i >= 0; --i) {
        // Comprueba una condicion antes de continuar.
        if (!proyectiles[i]->isActivo()) {
            // Declara o inicializa una variable.
            Proyectil* p = proyectiles.takeAt(i);
            // Declara o define la funcion removeItem.
            removeItem(p);
            // Declara o inicializa una variable.
            delete p;
        // Cierra el bloque anterior.
        }
    // Cierra el bloque anterior.
    }
// Cierra el bloque anterior.
}

// Continua la definicion de esta instruccion.
void Nivel::verificarCondicionMeta() {
    // Declara o define la funcion isMetaAbierta.
    bool abierta = isMetaAbierta();
    // Comprueba una condicion antes de continuar.
    if (itemMeta && textoMeta) {
        // Comprueba una condicion antes de continuar.
        if (abierta) {
            // Continua la definicion de esta instruccion.
            itemMeta->setBrush(QBrush(QColor(55, 195, 75, 190)));
            // Continua la definicion de esta instruccion.
            textoMeta->setPlainText(numeroNivel == 1 ? "¡ESCAPA\nAQUÍ!" : "¡PALENQUE\nLIBRE!");
        // Cierra el bloque anterior.
        } else if (numeroNivel == 1) {
            // Declara o define la funcion getRehenesLiberados.
            int faltan = rehenes.size() - getRehenesLiberados();
            // Continua la definicion de esta instruccion.
            textoMeta->setPlainText(QString("BLOQUEADO\nFaltan %1").arg(faltan));
        // Cierra el bloque anterior.
        } else {
            // Continua la definicion de esta instruccion.
            textoMeta->setPlainText(QString("PALENQUE\nGuardias: %1").arg(enemigos.size()));
        // Cierra el bloque anterior.
        }
    // Cierra el bloque anterior.
    }

    // Comprueba una condicion antes de continuar.
    if (abierta && jugador && jugador->hitboxGlobal().intersects(zonaMeta)) {
        // Emite una senal de Qt.
        emit nivelCompletado(numeroNivel, static_cast<int>(std::ceil(tiempoRestante)));
    // Cierra el bloque anterior.
    }
// Cierra el bloque anterior.
}

// Continua la definicion de esta instruccion.
void Nivel::actualizarEscena(qreal dt) {
    // Comprueba una condicion antes de continuar.
    if (timerMensajeEstado > 0.0) {
        // Continua la definicion de esta instruccion.
        timerMensajeEstado -= dt;
        // Comprueba una condicion antes de continuar.
        if (timerMensajeEstado <= 0.0) {
            // Continua la definicion de esta instruccion.
            mensajeEstado.clear();
        // Cierra el bloque anterior.
        }
    // Cierra el bloque anterior.
    }

    // Comprueba una condicion antes de continuar.
    if (timerEfectoMelee > 0.0) {
        // Continua la definicion de esta instruccion.
        timerEfectoMelee -= dt;
        // Comprueba una condicion antes de continuar.
        if (timerEfectoMelee <= 0.0 && efectoMelee) {
            // Declara o define la funcion removeItem.
            removeItem(efectoMelee);
            // Declara o inicializa una variable.
            delete efectoMelee;
            // Asigna un valor a la variable indicada.
            efectoMelee = nullptr;
        // Cierra el bloque anterior.
        }
    // Cierra el bloque anterior.
    }

    // Temporizador regresivo en Nivel 1
    // Comprueba una condicion antes de continuar.
    if (numeroNivel == 1) {
        // Asigna un valor a la variable indicada.
        tiempoRestante = std::max(0.0, tiempoRestante - dt);
        // Comprueba una condicion antes de continuar.
        if (tiempoRestante <= 0.0) {
            // Emite una senal de Qt.
            emit gameOverSolicitado("¡Se agotó el tiempo antes de escapar de la hacienda!");
            // Devuelve el resultado de esta funcion.
            return;
        // Cierra el bloque anterior.
        }
    // Cierra el bloque anterior.
    }

    // 1. Actualizar jugador (cinematica + fisica)
    // Comprueba una condicion antes de continuar.
    if (jugador) {
        // Continua la definicion de esta instruccion.
        jugador->actualizarTimers(dt);
        // Continua la definicion de esta instruccion.
        jugador->actualizarFisica(dt, colisionadores, anchoMundo, altoMundo);
        // Continua la definicion de esta instruccion.
        jugador->actualizarAnimacion();

        // Recoger mejoras al contacto
        // Recorre los elementos indicados.
        for (Mejora* m : mejoras) {
            // Comprueba una condicion antes de continuar.
            if (m && !m->isRecogida() && jugador->hitboxGlobal().intersects(m->sceneBoundingRect())) {
                // Declara o inicializa una variable.
                QString desc = (m->getTipo() == Mejora::SALUD) ? "+Salud"
                             // Continua la definicion de esta instruccion.
                             : (m->getTipo() == Mejora::MUNICION ? "+Munición" : "+Velocidad");
                // Continua la definicion de esta instruccion.
                m->aplicarA(jugador);
                // Emite una senal de Qt.
                emit puntosGanados(150, desc);
                // Declara o define la funcion mostrarEstado.
                mostrarEstado("¡Mejora recogida: " + desc + "!", 2.0);
            // Cierra el bloque anterior.
            }
        // Cierra el bloque anterior.
        }
    // Cierra el bloque anterior.
    }

    // 2. Actualizar enemigos e IA (patrulla, persecucion, rastreador inteligente)
    // Declara o inicializa una variable.
    QPointF centroMeta = zonaMeta.center();
    // Declara o inicializa una variable.
    QList<Enemigo*> copiaEnemigos = enemigos;
    // Recorre los elementos indicados.
    for (Enemigo* e : copiaEnemigos) {
        // Comprueba una condicion antes de continuar.
        if (!e) continue;
        // Continua la definicion de esta instruccion.
        e->actualizarIA(dt, jugador, colisionadores, centroMeta);
        // Continua la definicion de esta instruccion.
        e->actualizarFisica(dt, colisionadores, anchoMundo, altoMundo);
        // Continua la definicion de esta instruccion.
        e->actualizarAnimacion();

        // Colision cuerpo a cuerpo enemigo -> jugador
        // Comprueba una condicion antes de continuar.
        if (jugador && jugador->estaVivo() && !jugador->estaInvulnerable() &&
            // Continua la definicion de esta instruccion.
            jugador->hitboxGlobal().intersects(e->hitboxGlobal())) {
            // Continua la definicion de esta instruccion.
            jugador->recibirDano(15);
            // Declara o inicializa una variable.
            Vec2D rep = Vec2D{jugador->centroGlobal().x() - e->centroGlobal().x(),
                              // Continua la definicion de esta instruccion.
                              jugador->centroGlobal().y() - e->centroGlobal().y()}.normalized() * 260.0;
            // Continua la definicion de esta instruccion.
            jugador->aplicarImpulso(rep.x, jugador->isModoCenital() ? rep.y : -140.0);
        // Cierra el bloque anterior.
        }
    // Cierra el bloque anterior.
    }
    // Declara o define la funcion actualizarBarrasEnemigos.
    actualizarBarrasEnemigos();

    // 3. Actualizar mejoras flotantes
    // Recorre los elementos indicados.
    for (Mejora* m : mejoras) {
        // Comprueba una condicion antes de continuar.
        if (m) m->actualizarAnimacion(dt);
    // Cierra el bloque anterior.
    }

    // 4. Actualizar escombros parabolicos (Nivel 1)
    // Recorre los elementos indicados.
    for (int i = escombros.size() - 1; i >= 0; --i) {
        // Declara o inicializa una variable.
        Escombro* esc = escombros[i];
        // Continua la definicion de esta instruccion.
        esc->actualizar(dt, colisionadores, altoMundo);
        // Comprueba una condicion antes de continuar.
        if (esc->isPeligroso() && jugador && jugador->hitboxGlobal().intersects(esc->sceneBoundingRect())) {
            // Al golpear al jugador, reduce su velocidad temporalmente (como describe Momento2.docx)
            // Continua la definicion de esta instruccion.
            jugador->aplicarModificadorVelocidad(0.45, 2.2);
            // Continua la definicion de esta instruccion.
            jugador->recibirDano(8);
            // Continua la definicion de esta instruccion.
            esc->marcarInofensivo();
            // Declara o define la funcion mostrarEstado.
            mostrarEstado("¡Escombro parabólico! Velocidad reducida temporalmente", 2.2);
        // Cierra el bloque anterior.
        }
        // Comprueba una condicion antes de continuar.
        if (!esc->isActivo()) {
            // Continua la definicion de esta instruccion.
            escombros.removeAt(i);
            // Declara o define la funcion removeItem.
            removeItem(esc);
            // Declara o inicializa una variable.
            delete esc;
        // Cierra el bloque anterior.
        }
    // Cierra el bloque anterior.
    }

    // 5. Actualizar pendulos oscilatorios (Nivel 2)
    // Tambien actualiza la cuerda visual (QGraphicsLineItem) para que siga la bola.
    // Recorre los elementos indicados.
    for (int i = 0; i < pendulos.size(); ++i) {
        // Declara o inicializa una variable.
        PenduloPuas* pend = pendulos[i];
        // Comprueba una condicion antes de continuar.
        if (!pend) continue;
        // Continua la definicion de esta instruccion.
        pend->actualizar(dt);

        // Mueve la cuerda: desde el pivote hasta la posicion actual de la bola
        // Comprueba una condicion antes de continuar.
        if (i < cuerdasPendulo.size() && cuerdasPendulo[i]) {
            // Declara o inicializa una variable.
            QPointF bola = pend->posicionBola();
            // Declara o inicializa una variable.
            QLineF lineaCuerda = cuerdasPendulo[i]->line();
            // Continua la definicion de esta instruccion.
            cuerdasPendulo[i]->setLine(lineaCuerda.x1(), lineaCuerda.y1(),
                                       // Continua la definicion de esta instruccion.
                                       bola.x(), bola.y());
        // Cierra el bloque anterior.
        }

        // Comprueba una condicion antes de continuar.
        if (jugador && jugador->estaVivo() && !jugador->estaInvulnerable()) {
            // Declara o inicializa una variable.
            QPointF bPos = pend->posicionBola();
            // Declara o inicializa una variable.
            qreal r = pend->getRadioBola();
            // Declara o inicializa una variable.
            QRectF jRect = jugador->hitboxGlobal();
            // Declara o inicializa una variable.
            qreal cx = std::clamp(bPos.x(), jRect.left(), jRect.right());
            // Declara o inicializa una variable.
            qreal cy = std::clamp(bPos.y(), jRect.top(), jRect.bottom());
            // Declara o inicializa una variable.
            qreal dx = bPos.x() - cx;
            // Declara o inicializa una variable.
            qreal dy = bPos.y() - cy;
            // Comprueba una condicion antes de continuar.
            if (dx * dx + dy * dy <= r * r) {
                // Continua la definicion de esta instruccion.
                jugador->recibirDano(pend->getDano());
                // Declara o inicializa una variable.
                qreal tvx = 0.0, tvy = 0.0;
                // Continua la definicion de esta instruccion.
                pend->velocidadTangencial(tvx, tvy);
                // Continua la definicion de esta instruccion.
                jugador->aplicarImpulso(tvx * 0.75, tvy * 0.75);
                // Declara o define la funcion mostrarEstado.
                mostrarEstado("¡Golpeado por péndulo oscilatorio!", 1.8);
            // Cierra el bloque anterior.
            }
        // Cierra el bloque anterior.
        }
    // Cierra el bloque anterior.
    }

    // 6. Actualizar cañones (Nivel 2)
    // Recorre los elementos indicados.
    for (Canion* can : caniones) {
        // Comprueba una condicion antes de continuar.
        if (can && can->actualizar(dt)) {
            // Declara o inicializa una variable.
            QPointF boca = can->bocaCanion();
            // Declara o define la funcion Proyectil.
            auto* bala = new Proyectil(Proyectil::BALA_CANION,
                                       boca.x(), boca.y(),
                                       can->getDirX() * can->getVelocidadBala(),
                                       can->getDirY() * can->getVelocidadBala(),
                                       can->getDanoBala());
            proyectiles.append(bala);
            addItem(bala);
        }
    }

    // 7. Actualizar proyectiles y resolver colisiones elasticas
    // Recorre los elementos indicados.
    for (Proyectil* p : proyectiles) {
        // Comprueba una condicion antes de continuar.
        if (p) p->actualizar(dt, colisionadores, anchoMundo, altoMundo);
    }
    resolverColisionesProyectiles();

    // 8. Verificar vidas del jugador
    if (jugador && !jugador->estaVivo()) {
        if (jugador->consumirVidaYReiniciarSalud()) {
            mostrarEstado(QString("¡Perdiste una vida! Vidas restantes: %1").arg(jugador->getVidas()), 2.5);
        } else {
            // Emite una senal de Qt.
            emit gameOverSolicitado("Benkos Biohó cayó en combate ante la guardia española.");
            return;
        }
    }

    // 9. Verificar meta de escape
    verificarCondicionMeta();
}
