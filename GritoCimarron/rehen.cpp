// Incluye la cabecera rehen.h.
#include "rehen.h"

// Continua la definicion de esta instruccion.
Rehen::Rehen(int puntos, QGraphicsItem* parent)
    // Declara o define la funcion Objeto.
    : Objeto(parent),
    // Declara o define la funcion liberado.
    liberado(false),
    // Declara o define la funcion puntosRecompensa.
    puntosRecompensa(puntos) {
    // Continua la definicion de esta instruccion.
    hoja.cargar("sprites/rehen.png", 40, 48, 4, 2, 100.0f);
    // Declara o define la funcion setZValue.
    setZValue(8);
    // Declara o define la funcion actualizarAnimacion.
    actualizarAnimacion();

    // Declara o define la funcion QTimer.
    timerAnimacion = new QTimer(this);
    // Conecta una senal con su ranura.
    connect(timerAnimacion, &QTimer::timeout, this, &Rehen::actualizarAnimacion);
    // Continua la definicion de esta instruccion.
    timerAnimacion->start(180);
// Cierra el bloque anterior.
}

// Declara o define la funcion Rehen.
Rehen::~Rehen() {
    // Comprueba una condicion antes de continuar.
    if (timerAnimacion) timerAnimacion->stop();
// Cierra el bloque anterior.
}

// Continua la definicion de esta instruccion.
void Rehen::cargarHojaSprites(const QString& ruta, int anchoFrame, int altoFrame,
                              // Continua la definicion de esta instruccion.
                              int columnas, int filas, float porcentajeEscala) {
    // Continua la definicion de esta instruccion.
    hoja.cargar(ruta, anchoFrame, altoFrame, columnas, filas, porcentajeEscala);
    // Asigna un valor a la variable indicada.
    frameActual = 0;
    // Declara o define la funcion actualizarAnimacion.
    actualizarAnimacion();
// Cierra el bloque anterior.
}

// Continua la definicion de esta instruccion.
void Rehen::liberar() {
    // Comprueba una condicion antes de continuar.
    if (!liberado) {
        // Asigna un valor a la variable indicada.
        liberado = true;
        // Asigna un valor a la variable indicada.
        interactuable = false;
        // CORREGIDO: al cambiar de fila 0 -> 1 hay que resetear el frame,
        // si no la animacion de liberado empezaba a mitad (frame 2 o 3).
        // Asigna un valor a la variable indicada.
        frameActual = 0;
        // Declara o define la funcion actualizarAnimacion.
        actualizarAnimacion();
    // Cierra el bloque anterior.
    }
// Cierra el bloque anterior.
}

// Declara o define la funcion liberar.
void Rehen::interactuar() { liberar(); }
// Continua la definicion de esta instruccion.
bool Rehen::isLiberado() const { return liberado; }
// Continua la definicion de esta instruccion.
int Rehen::getPuntosRecompensa() const { return puntosRecompensa; }

// Continua la definicion de esta instruccion.
void Rehen::actualizarAnimacion() {
    // Comprueba una condicion antes de continuar.
    if (!hoja.tieneSprites()) return;
    // Declara o inicializa una variable.
    int fila = (liberado && hoja.getFilas() > 1) ? 1 : 0;
    // CORREGIDO: si frameActual quedo fuera por un cambio de hoja, clamp.
    // Declara o define la funcion qMax.
    int cols = qMax(1, hoja.getColumnas());
    // Comprueba una condicion antes de continuar.
    if (frameActual >= cols) frameActual = 0;
    // Declara o define la funcion setPixmap.
    setPixmap(hoja.obtenerSprite(fila, frameActual));
    // Asigna un valor a la variable indicada.
    frameActual = (frameActual + 1) % cols;
// Cierra el bloque anterior.
}
