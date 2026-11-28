#ifndef HOJASPRITES_H
#define HOJASPRITES_H
#include <QPixmap>
#include <QString>
#include <QVector>
#include <QColor>

// Carga una hoja de sprites conociendo:
// - ruta de la imagen
// - ancho y alto de cada sprite (en pixeles)
// - cantidad de columnas (sprites por fila) y filas (sprites por columna)
// Permite acceder rapido a cualquier sprite con obtenerSprite(fila, columna).
class HojaSprites {
private:
    QVector<QPixmap> spritesNormales;
    QVector<QPixmap> spritesEspejo;
    int anchoSprite = 0;
    int altoSprite = 0;
    int columnas = 1;
    int filas = 1;
    bool cargada = false;

public:
    HojaSprites() = default;
    HojaSprites(const QString& ruta, int ancho, int alto,
                int numColumnas, int numFilas, float escalaPorcentaje = 100.0f);

    bool cargar(const QString& ruta, int ancho, int alto,
                int numColumnas, int numFilas, float escalaPorcentaje = 100.0f,
                const QColor& colorTemporal = QColor(120, 120, 140));

    // Acceso rapido O(1) al sprite en (fila, columna)
    QPixmap obtenerSprite(int fila, int columna, bool voltearHorizontal = false) const;

    bool estaCargada() const { return cargada; }
    bool tieneSprites() const { return !spritesNormales.isEmpty(); }
    int getColumnas() const { return columnas; }
    int getFilas() const { return filas; }
    int getTotalSprites() const { return spritesNormales.size(); }
};

// HOJASPRITES_H
#endif 
