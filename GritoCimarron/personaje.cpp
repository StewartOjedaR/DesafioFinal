#include "personaje.h"
#include "fisica.h"
#include <algorithm>
#include <cmath>

Personaje::Personaje(int saludInicial, QGraphicsItem* parent)
    : QObject(), QGraphicsPixmapItem(parent),
    salud(saludInicial), saludMaxima(saludInicial)
{
}
Personaje::~Personaje() {}

void Personaje::setMoverIzquierda(bool activo) {
    movIzquierda = activo;
    if (activo) mirandoDerecha = false;
}

void Personaje::setMoverDerecha(bool activo) {
    movDerecha = activo;
    if (activo) mirandoDerecha = true;
}

void Personaje::setMoverArriba(bool activo) { movArriba = activo; }
void Personaje::setMoverAbajo(bool activo)  { movAbajo  = activo; }
void Personaje::solicitarSalto()            { saltar    = true;  }

bool Personaje::getMoverIzquierda() const { return movIzquierda; }
bool Personaje::getMoverDerecha()   const { return movDerecha;   }
bool Personaje::getMoverArriba()    const { return movArriba;    }
bool Personaje::getMoverAbajo()     const { return movAbajo;     }

qreal Personaje::getVx() const { return vx; }
qreal Personaje::getVy() const { return vy; }
qreal Personaje::getVelocidad() const { return velocidad; }
void  Personaje::setVx(qreal v) { vx = v; }
void  Personaje::setVy(qreal v) { vy = v; }
void  Personaje::setVelocidad(qreal v) { velocidad = v; }

void Personaje::setModoCenital(bool activo)     { modoCenital   = activo; }
bool Personaje::isModoCenital()    const { return modoCenital;   }
bool Personaje::isEnElSuelo()      const { return enElSuelo;     }
bool Personaje::isMirandoDerecha() const { return mirandoDerecha; }
void Personaje::setMirandoDerecha(bool d) { mirandoDerecha = d; }
qreal Personaje::getFactorVelocidad() const { return factorVelocidad; }

void Personaje::aplicarImpulso(qreal Jx_sobre_m, qreal Jy_sobre_m) {
    impulsoX += Jx_sobre_m;
    impulsoY += Jy_sobre_m;
}

void Personaje::aplicarModificadorVelocidad(qreal factor, qreal duracionSeg) {
    factorVelocidad = factor;
    timerFactorVelocidad = duracionSeg;
}

void Personaje::recibirDano(int cantidad) {
    if (timerInvulnerable > 0.0) return;
    salud = std::max(0, salud - cantidad);
    timerInvulnerable = 0.9;
}
void Personaje::curar(int cantidad) {
    salud = std::min(saludMaxima, salud + cantidad);
}
int  Personaje::getSalud()       const { return salud;        }
int  Personaje::getSaludMaxima() const { return saludMaxima;  }
bool Personaje::estaVivo()       const { return salud > 0;    }
bool Personaje::estaInvulnerable() const { return timerInvulnerable > 0.0; }

// ============================================================
// Sprites
// ============================================================

void Personaje::cargarHojaSprites(const QString& ruta,
                                  // Continua la definicion de esta instruccion.
                                  int anchoFrame, int altoFrame,
                                  // Continua la definicion de esta instruccion.
                                  int columnas, int filas,
                                  // Continua la definicion de esta instruccion.
                                  float escala)
{
    hoja.cargar(ruta, anchoFrame, altoFrame, columnas, filas, escala);
    // CORREGIDO: al cargar una hoja nueva, resetea el estado de animacion.
    // Antes quedaba fila/frame de la hoja anterior y podia mostrar un
    // frame fuera de rango o empezar a mitad de la animacion.
    filaAnimacion = filaIdle;
    frameActual = 0;
    contadorFrames = 0;
    filaForzada = -1;
    ticksFilaForzada = 0;
    if (hoja.tieneSprites()) {
        setPixmap(hoja.obtenerSprite(filaAnimacion, 0));
    }
}
void Personaje::setFilasAnimacion(int idle, int caminar, int saltar, int caer) {
    filaIdle = idle;
    filaCaminar = caminar;
    filaSaltar = saltar;
    filaCaer = caer;
}

void Personaje::forzarAnimacion(int fila, int duracionTicks) {
    if (!hoja.tieneSprites()) return;
    int filas = hoja.getFilas();
    // CORREGIDO: no hacer clamp con (0, -1) si la hoja esta vacia.
    int f = (filas > 0) ? std::clamp(fila, 0, filas - 1) : 0;
    filaForzada = f;
    ticksFilaForzada = std::max(1, duracionTicks);
    if (f != filaAnimacion) {
        filaAnimacion = f;
        frameActual = 0;
        contadorFrames = 0;
    }
}

void Personaje::cancelarAnimacionForzada() {
    filaForzada = -1;
    ticksFilaForzada = 0;
}

void Personaje::setFilaAnimacion(int fila) {
    // Antes: solo cambiaba filaAnimacion y al siguiente frame
    // actualizarAnimacion() la pisaba. Ahora la fuerza 10 ticks
    // para que si se vea (util para ataque/golpe).
    forzarAnimacion(fila, 10);
}

QRectF Personaje::hitboxGlobal() const {
    return mapToScene(boundingRect()).boundingRect();
}
QPointF Personaje::centroGlobal() const {
    return mapToScene(boundingRect().center());
}

void Personaje::actualizarPosicion() {
    // OJO: no llamar a esto Y a actualizarFisica() en el mismo frame,
    // se moveria el doble. Usar solo actualizarFisica().
    setPos(x() + vx * 0.016, y() + vy * 0.016);
}

void Personaje::actualizarFisica(qreal dt,
                                 const QList<QRectF>& colisionadores,
                                 qreal anchoMundo, qreal altoMundo)
{
    if (timerInvulnerable > 0.0) {
        timerInvulnerable = std::max(0.0, timerInvulnerable - dt);
        setOpacity((static_cast<int>(timerInvulnerable * 16) % 2 == 0) ? 0.45 : 1.0);
    } else {
        setOpacity(1.0);
    }

    if (timerFactorVelocidad > 0.0) {
        timerFactorVelocidad -= dt;
        if (timerFactorVelocidad <= 0.0) {
            factorVelocidad = 1.0;
            timerFactorVelocidad = 0.0;
        }
    }

    qreal rapEfectiva = velocidad * factorVelocidad;
    qreal dirX = (movDerecha ? 1.0 : 0.0) - (movIzquierda ? 1.0 : 0.0);
    if (dirX > 0.0) mirandoDerecha = true;
    // Ejecuta la rama alternativa.
    else if (dirX < 0.0) mirandoDerecha = false;

    if (!modoCenital) {
        vx = dirX * rapEfectiva + impulsoX;

        if (saltar && enElSuelo) {
            vy = Fisica::v0_salto;
            enElSuelo = false;
        }
        saltar = false;

        qreal dummyX = x();
        qreal nuevoY = y();
        qreal dummyVx = 0.0;
        Fisica::integrarMRUA(dummyX, nuevoY, dummyVx, vy, 0.0, Fisica::g, dt);

        // CORREGIDO: antes impulsoY se acumulaba pero NUNCA se usaba en
        // modo lateral, asi que el golpe del pendulo / explosion no te
        // empujaba en Y. Ahora suma su desplazamiento a nuevoY.
        // No se suma a vy cada frame porque vy ya persiste con gravedad
        // (sumarlo cada frame lo duplicaria). Solo desplaza.
        nuevoY += impulsoY * dt;
        if (impulsoY < -10.0 && enElSuelo) enElSuelo = false;

        setX(x() + vx * dt);
        QRectF hb = hitboxGlobal();
        // Recorre los elementos indicados.
        for (const QRectF& muro : colisionadores) {
            if (hb.intersects(muro)) {
                if (vx > 0.0) setX(x() - (hb.right()  - muro.left()));
                // Ejecuta la rama alternativa.
                else if (vx < 0.0) setX(x() + (muro.right() - hb.left()));
                vx = 0.0;
                impulsoX = 0.0;
                hb = hitboxGlobal();
            }
        }
        if (x() < 0.0) setX(0.0);
        qreal maxW = anchoMundo - boundingRect().width();
        if (x() > maxW) setX(maxW);

        qreal prevY = y();
        setY(nuevoY);
        enElSuelo = false;
        hb = hitboxGlobal();

        // Recorre los elementos indicados.
        for (const QRectF& plat : colisionadores) {
            if (hb.intersects(plat)) {
                if (vy >= 0.0 && (prevY + boundingRect().height() - 16) <= plat.top() + 18) {
                    setY(y() - (hb.bottom() - plat.top()));
                    vy = 0.0;
                    // al aterrizar se cancela el empuje vertical
                    impulsoY = 0.0; 
                    enElSuelo = true;
                }
                // Ejecuta la rama alternativa.
                else if (vy < 0.0 && hb.top() < plat.bottom() && (prevY >= plat.bottom() - 18)) {
                    setY(y() + (plat.bottom() - hb.top()));
                    vy = 0.0;
                    // al aterrizar se cancela el empuje vertical
                    impulsoY = 0.0;
                }
                hb = hitboxGlobal();
            }
        }

        qreal maxH = altoMundo - boundingRect().height();
        if (y() >= maxH) {
            setY(maxH);
            vy = 0.0;
            impulsoY = 0.0;
            enElSuelo = true;
        }
        if (y() < 0.0) {
            setY(0.0);
            if (vy < 0.0) vy = 0.0;
        }
    }
    // Ejecuta la rama alternativa.
    else {
        qreal dirY = (movAbajo ? 1.0 : 0.0) - (movArriba ? 1.0 : 0.0);
        Vec2D dir = Vec2D{dirX, dirY}.normalized();
        vx = dir.x * rapEfectiva + impulsoX;
        vy = dir.y * rapEfectiva + impulsoY;

        setX(x() + vx * dt);
        QRectF hb = hitboxGlobal();
        // Recorre los elementos indicados.
        for (const QRectF& muro : colisionadores) {
            if (hb.intersects(muro)) {
                if (vx > 0.0) setX(x() - (hb.right()  - muro.left()));
                // Ejecuta la rama alternativa.
                else if (vx < 0.0) setX(x() + (muro.right() - hb.left()));
                vx = 0.0;
                impulsoX = 0.0;
                hb = hitboxGlobal();
            }
        }
        if (x() < 0.0) setX(0.0);
        qreal maxW = anchoMundo - boundingRect().width();
        if (x() > maxW) setX(maxW);

        setY(y() + vy * dt);
        hb = hitboxGlobal();
        // Recorre los elementos indicados.
        for (const QRectF& muro : colisionadores) {
            if (hb.intersects(muro)) {
                if (vy > 0.0) setY(y() - (hb.bottom() - muro.top()));
                // Ejecuta la rama alternativa.
                else if (vy < 0.0) setY(y() + (muro.bottom() - hb.top()));
                vy = 0.0;
                impulsoY = 0.0;
                hb = hitboxGlobal();
            }
        }
        if (y() < 0.0) setY(0.0);
        qreal maxH = altoMundo - boundingRect().height();
        if (y() > maxH) setY(maxH);
    }

    Fisica::aplicarAmortiguamiento(impulsoX, impulsoY, 6.5, dt);
}

void Personaje::actualizarAnimacion() {
    if (!hoja.tieneSprites()) return;

    int cols = std::max(1, hoja.getColumnas());
    int filasDisponibles = hoja.getFilas();

    // --- 1. Decidir que fila queremos ---
    int filaDeseada = filaIdle;
    // ¿avanza frame a frame?
    bool ciclico = false;   
    // ¿se queda en una pose?
    bool frameFijo = false; 
    int frameFijoIdx = 0;

    bool moviendose = (std::abs(vx) > 8.0) || (modoCenital && std::abs(vy) > 8.0);

    if (filaForzada >= 0) {
        // Ataque / golpe: prioridad total
        filaDeseada = filaForzada;
        ciclico = true;
        ticksFilaForzada--;
        if (ticksFilaForzada <= 0) filaForzada = -1;
    }
    // Ejecuta la rama alternativa.
    else if (!modoCenital && !enElSuelo) {
        // EN EL AIRE: nunca ciclar caminar aqui.
        // Antes hacias: si vx != 0 -> ciclabas caminar en el aire,
        // y si saltabas quieto (vx==0) -> te ponia idle en el aire.
        // subiendo
        if (vy < 0.0) filaDeseada = filaSaltar; 
        // bajando
        else          filaDeseada = filaCaer;   
        // Asigna un valor a la variable indicada.
        frameFijo = true;
        // pose de salto. Si tu salto tiene 2 frames,
        frameFijoIdx = 0; 
        // pon 0 para subida y ultimo para caida si quieres.
    }
    else if (moviendose) {
        filaDeseada = filaCaminar;
        ciclico = true;
    }
    // Ejecuta la rama alternativa.
    else {
        filaDeseada = filaIdle;
        frameFijo = true;
        // pose de salto. Si tu salto tiene 2 frames,
        frameFijoIdx = 0;
    }

    // Clamp seguro (si tu hoja solo tiene 2 filas, salto/caida caen a caminar/idle)
    if (filasDisponibles > 0)
        filaDeseada = std::clamp(filaDeseada, 0, filasDisponibles - 1);

    // --- 2. Si cambio la fila, resetear el frame ---
    // Antes no lo hacia: pasaba de caminar frame 3 a salto frame 3
    // y el salto empezaba a mitad.
    if (filaDeseada != filaAnimacion) {
        filaAnimacion = filaDeseada;
        frameActual = 0;
        contadorFrames = 0;
    }

    // --- 3. Avanzar o fijar el frame ---
    if (frameFijo) {
        frameActual = std::clamp(frameFijoIdx, 0, cols - 1);
        contadorFrames = 0;
    } else if (ciclico) {
        contadorFrames++;
        if (contadorFrames >= velocidadAnimacion) {
            contadorFrames = 0;
            frameActual = (frameActual + 1) % cols;
        }
    } else {
        frameActual = 0;
        contadorFrames = 0;
    }

    // --- 4. Cambiar el pixmap sin hundir / flotar al personaje ---
    // Si el sprite de salto es mas alto que el de caminar, boundingRect()
    // cambia y el personaje se hundia. Guardamos el pie (bottom) y lo
    // restauramos despues del cambio.
    qreal bottomAntes = y() + boundingRect().height();
    setPixmap(hoja.obtenerSprite(filaAnimacion, frameActual, !mirandoDerecha));
    qreal bottomDespues = y() + boundingRect().height();
    if (std::abs(bottomDespues - bottomAntes) > 0.5)
        setY(y() + (bottomAntes - bottomDespues));
}