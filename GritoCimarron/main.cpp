#include <QApplication>
#include "juego.h"

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    // Creo la instancia de la ventana Juego
    Juego juego;
    // Prepara el menu y el nivel inicial del juego
    juego.iniciarJuego();
    // Muestra la ventana en pantalla
    juego.show();
    // Entra en el bucle de eventos y devuelve su resultado al terminar
    return a.exec();
}
