#ifndef MEJORA_H
#define MEJORA_H

#include "objeto.h"
#include "hojasprites.h"

// Declara la clase Jugador.
class Jugador;

class Mejora : public Objeto {
    // Activa las senales y ranuras de Qt en esta clase.
    Q_OBJECT

public:
    // Declara la enumeracion Tipo.
    enum Tipo {
        // Asigna un valor a la variable indicada.
        SALUD = 0,
        // Asigna un valor a la variable indicada.
        MUNICION = 1,
        // Asigna un valor a la variable indicada.
        VELOCIDAD = 2
    };

private:
    Tipo tipo;
    int valor;
    bool recogida = false;
    qreal baseY = 0.0;
    qreal tiempoAnim = 0.0;
    HojaSprites hoja;

public:
    explicit Mejora(Tipo tipoMejora = SALUD, int valorMejora = 35, QGraphicsItem* parent = nullptr);
    virtual ~Mejora();

    void setPosicionBase(qreal x, qreal y);
    void actualizarAnimacion(qreal dt);
    void aplicarA(Jugador* jugador);
    void interactuar() override;

    Tipo getTipo() const { return tipo; }
    int getValor() const { return valor; }
    bool isRecogida() const { return recogida; }
};

// MEJORA_H
#endif 
