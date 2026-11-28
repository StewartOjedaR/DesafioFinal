#include "hojasprites.h"
#include <QTransform>
#include <QDebug>
#include <algorithm>
HojaSprites::HojaSprites(const QString& ruta, int ancho, int alto,
                         int numColumnas, int numFilas, float escalaPorcentaje) {
    cargar(ruta, ancho, alto, numColumnas, numFilas, escalaPorcentaje);
}

bool HojaSprites::cargar(const QString& ruta, int ancho, int alto,
                         int numColumnas, int numFilas, float escalaPorcentaje,
                         const QColor& colorTemporal) {
    spritesNormales.clear();
    spritesEspejo.clear();
    anchoSprite = std::max(1, ancho);
    altoSprite = std::max(1, alto);
    columnas = std::max(1, numColumnas);
    filas = std::max(1, numFilas);
    float factor = std::max(1.0f, escalaPorcentaje) / 100.0f;
    int anchoFinal = std::max(1, static_cast<int>(anchoSprite * factor));
    int altoFinal = std::max(1, static_cast<int>(altoSprite * factor));
    QPixmap imagen(ruta);
    if (imagen.isNull()) {
        // Si aun no existe el archivo de sprites, crea un cuadro temporal del tamaño esperado
        qDebug() << "Aviso: falta la hoja de sprites" << ruta;
        // Asigna un valor a la variable indicada.
        cargada = false;
        QPixmap cuadro(anchoFinal, altoFinal);
        cuadro.fill(colorTemporal);
        spritesNormales.fill(cuadro, filas * columnas);
        spritesEspejo.fill(cuadro, filas * columnas);
        return false;
    }

    int colsReales = std::max(1, imagen.width() / anchoSprite);
    int filasReales = std::max(1, imagen.height() / altoSprite);
    columnas = std::min(columnas, colsReales);
    filas = std::min(filas, filasReales);
    QTransform espejo;
    espejo.scale(-1.0, 1.0);

    spritesNormales.reserve(filas * columnas);
    spritesEspejo.reserve(filas * columnas);

    // Recortar cada sprite (fila, columna) una sola vez al cargar
    // Recorre los elementos indicados.
    for (int f = 0; f < filas; ++f) {
        // Recorre los elementos indicados.
        for (int c = 0; c < columnas; ++c) {
            QPixmap recorte = imagen.copy(c * anchoSprite, f * altoSprite,
                                          anchoSprite, altoSprite);
            QPixmap escalado = recorte.scaled(anchoFinal, altoFinal,
                                              Qt::IgnoreAspectRatio,
                                              Qt::SmoothTransformation);
            spritesNormales.append(escalado);
            spritesEspejo.append(escalado.transformed(espejo));
        }
    }

    cargada = true;
    return true;
}

QPixmap HojaSprites::obtenerSprite(int fila, int columna, bool voltearHorizontal) const {
    if (spritesNormales.isEmpty()) return QPixmap();

    int f = std::clamp(fila, 0, filas - 1);
    int c = std::clamp(columna, 0, columnas - 1);
    int indice = f * columnas + c;

    return voltearHorizontal ? spritesEspejo[indice] : spritesNormales[indice];
}
