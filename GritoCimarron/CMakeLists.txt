cmake_minimum_required(VERSION 3.16)

project(GritoCimarron LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

add_executable(GritoCimarron
    main.cpp
    arma.h arma.cpp
    enemigo.h enemigo.cpp
    escombro.h escombro.cpp
    fisica.h fisica.cpp
    hojasprites.h hojasprites.cpp
    jaula.h jaula.cpp
    juego.h juego.cpp
    jugador.h jugador.cpp
    mejora.h mejora.cpp
    nivel.h nivel.cpp
    objeto.h objeto.cpp
    personaje.h personaje.cpp
    proyectil.h proyectil.cpp
    puntuacion.h puntuacion.cpp
    rehen.h rehen.cpp
    trampa.h trampa.cpp
    recursos.qrc
)

target_link_libraries(GritoCimarron PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
)

include(GNUInstallDirs)
install(TARGETS GritoCimarron
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)