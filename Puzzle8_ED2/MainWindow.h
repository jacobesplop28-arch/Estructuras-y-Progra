#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QSpinBox>
#include <QComboBox>
#include <QTableWidget>
#include <QTimer>
#include "ModoJuego.h"
#include "GestorPuntuaciones.h"

/**
 * @class MainWindow
 * @brief Ventana principal en Qt Widgets para el 8-Puzzle (Modos Manual, Inteligente, Niveles y Records).
 */
class MainWindow : public QMainWindow {
    Q_OBJECT

private:
    QStackedWidget* paginas;
    Puzzle8::ModoManual modoManual;
    Puzzle8::ModoInteligente modoInteligente;
    Puzzle8::ModoJuego* modoActivo;
    Puzzle8::GestorPuntuaciones gestorPuntos;
    bool esModoManual;
    int nivelActual;
    int segundosRestantes;

    // Pagina 0: Menu
    QLineEdit* txtAlias;
    QComboBox* comboNivel;

    // Pagina 1: Tablero
    QPushButton* botones[3][3];
    QLabel* lblJugador;
    QLabel* lblTiempo;
    QLabel* lblMovimientos;
    QPushButton* btnNuevo;
    QPushButton* btnPista;
    QPushButton* btnPaso;
    QTimer* timerAuto;
    QTimer* timerNivel2;

    // Pagina 2: Configuracion Modo Inteligente
    QSpinBox* spinInicio[3][3];
    QSpinBox* spinMeta[3][3];

    // Pagina 3: Tabla de Puntuaciones
    QTableWidget* tablaRecords;

    void armarPaginaMenu();
    void armarPaginaJuego();
    void armarPaginaConfigInteligente();
    void armarPaginaRecords();
    void refrescarTablero(const Puzzle8::Tablero& t, const Puzzle8::Tablero* sugerencia = nullptr);
    void refrescarTablaRecords();

private slots:
    void iniciarPartidaManual();
    void abrirConfigInteligente();
    void iniciarPartidaInteligente();
    void clicFicha(int f, int c);
    void pedirSugerencia();
    void avanzarPasoAuto();
    void tickNivel2();
    void abrirRecords();

public:
    /** @brief Constructor de la ventana principal. */
    MainWindow(QWidget* parent = nullptr);
};

#endif