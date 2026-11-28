#ifndef REHEN_H
#define REHEN_H

#include "objeto.h"
#include "hojasprites.h"
#include <QTimer>

class Rehen : public Objeto {
    // Activa las senales y ranuras de Qt en esta clase.
    Q_OBJECT

private:
    bool liberado = false;
    int puntosRecompensa = 500;

    HojaSprites hoja;
    int frameActual = 0;
    QTimer* timerAnimacion = nullptr;

public:
    explicit Rehen(int puntos = 500, QGraphicsItem* parent = nullptr);
    virtual ~Rehen();

    void cargarHojaSprites(const QString& ruta, int anchoFrame, int altoFrame,
                           int columnas, int filas, float porcentajeEscala = 100.0f);
    void interactuar() override;
    void liberar();

    bool isLiberado() const;
    int getPuntosRecompensa() const;

public slots:
    void actualizarAnimacion();
};

// REHEN_H
#endif 
