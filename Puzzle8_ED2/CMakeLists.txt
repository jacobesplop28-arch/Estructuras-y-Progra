cmake_minimum_required(VERSION 3.19)
project(Puzzle8_ED2 LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(Puzzle8_ED2
    WIN32 MACOSX_BUNDLE
    main.cpp
    MainWindow.cpp
    MainWindow.h
    Tablero.h
    Tablero.cpp
    Estructuras.h
    Estructuras.cpp
    ModoJuego.h
    ModoJuego.cpp
    GestorPuntuaciones.h
    GestorPuntuaciones.cpp
)

target_link_libraries(Puzzle8_ED2
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS Puzzle8_ED2
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET Puzzle8_ED2
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
