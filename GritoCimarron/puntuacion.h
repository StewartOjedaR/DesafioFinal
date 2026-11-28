#ifndef PUNTUACION_H
#define PUNTUACION_H

#include <QGraphicsTextItem>
#include <QFont>

class Puntuacion : public QGraphicsTextItem {
private:
    int puntosActuales = 0;
    int recordMaximo = 0;

public:
    explicit Puntuacion(QGraphicsItem* parent = nullptr);
    virtual ~Puntuacion();

    void agregarPuntos(int cantidad);
    void agregarPuntosRehen(int recompensas);
    void agregarPuntosEnemigo(int puntosEnemigo);
    int calcularBonusFinalNivel(int tiempoRestanteSeg, int vidasRestantes);
    void reiniciarPuntos();

    int getPuntosActuales() const;
    int getRecordMaximo() const;

    void actualizarTexto();
};

// PUNTUACION_H
#endif 
