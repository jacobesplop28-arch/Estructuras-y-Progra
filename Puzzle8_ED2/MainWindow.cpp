#include "MainWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QMessageBox>
#include <cstdlib>
#include <ctime>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    setWindowTitle("8-Puzzle - Paso 2 (Modo Manual)");
    resize(450, 520);

    // El QStackedWidget sera nuestro widget central
    paginas = new QStackedWidget(this);
    setCentralWidget(paginas);

    armarPaginaMenu();  // Indice 0
    armarPaginaJuego(); // Indice 1

    paginas->setCurrentIndex(0);
}

void MainWindow::armarPaginaMenu() {
    QWidget* pagMenu = new QWidget(this);
    QVBoxLayout* lay = new QVBoxLayout(pagMenu);
    lay->setSpacing(15);
    lay->setContentsMargins(40, 40, 40, 40);

    QLabel* titulo = new QLabel("8-PUZZLE", pagMenu);
    titulo->setAlignment(Qt::AlignCenter);
    titulo->setStyleSheet("font-size: 24px; font-weight: bold;");

    txtAlias = new QLineEdit(pagMenu);
    txtAlias->setPlaceholderText("Escribe tu alias...");

    QPushButton* btnJugar = new QPushButton("Iniciar Modo Manual", pagMenu);
    btnJugar->setMinimumHeight(40);

    lay->addWidget(titulo);
    lay->addWidget(txtAlias);
    lay->addWidget(btnJugar);
    lay->addStretch();

    connect(btnJugar, &QPushButton::clicked, this, &MainWindow::iniciarPartidaManual);

    paginas->addWidget(pagMenu);
}

void MainWindow::armarPaginaJuego() {
    QWidget* pagJuego = new QWidget(this);
    QVBoxLayout* layPrincipal = new QVBoxLayout(pagJuego);

    // Barra superior de informacion
    QHBoxLayout* barraInfo = new QHBoxLayout();
    lblJugador = new QLabel("Jugador: -", pagJuego);
    lblMovimientos = new QLabel("Movimientos: 0", pagJuego);
    barraInfo->addWidget(lblJugador);
    barraInfo->addStretch();
    barraInfo->addWidget(lblMovimientos);

    // Cuadricula 3x3 de botones
    QGridLayout* grid = new QGridLayout();
    grid->setSpacing(6);
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            botones[i][j] = new QPushButton("", pagJuego);
            botones[i][j]->setMinimumSize(110, 110);
            grid->addWidget(botones[i][j], i, j);

            connect(botones[i][j], &QPushButton::clicked, this, [this, i, j]() {
                clicFicha(i, j);
            });
        }
    }

    // Botones inferiores
    QHBoxLayout* barraBotones = new QHBoxLayout();
    QPushButton* btnNuevo = new QPushButton("Mezclar Nuevo", pagJuego);
    QPushButton* btnPista = new QPushButton("Sugerir Jugada (A*)", pagJuego);
    QPushButton* btnMenu = new QPushButton("Menu", pagJuego);

    barraBotones->addWidget(btnNuevo);
    barraBotones->addWidget(btnPista);
    barraBotones->addWidget(btnMenu);

    connect(btnNuevo, &QPushButton::clicked, this, &MainWindow::iniciarPartidaManual);
    connect(btnPista, &QPushButton::clicked, this, &MainWindow::pedirSugerencia);
    connect(btnMenu, &QPushButton::clicked, this, [this]() {
        paginas->setCurrentIndex(0);
    });

    layPrincipal->addLayout(barraInfo);
    layPrincipal->addLayout(grid);
    layPrincipal->addLayout(barraBotones);

    paginas->addWidget(pagJuego);
}

void MainWindow::refrescarTablero(const Puzzle8::Tablero* sugerencia) {
    const Puzzle8::Tablero& actual = modoManual.getActual();
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            int val = actual.getValor(i, j);
            if (val == 0) {
                botones[i][j]->setText("");
                botones[i][j]->setStyleSheet("background-color: #2c3e50; border-radius: 6px;");
            } else {
                botones[i][j]->setText(QString::number(val));
                // Si en la sugerencia el 0 paso a esta casilla, esta es la ficha que conviene mover
                bool esPista = (sugerencia != nullptr && sugerencia->getValor(i, j) == 0);
                if (esPista) {
                    botones[i][j]->setStyleSheet(
                        "font-size: 26px; font-weight: bold; background-color: #f39c12; color: white; border-radius: 6px;");
                } else {
                    botones[i][j]->setStyleSheet(
                        "font-size: 26px; font-weight: bold; background-color: #3498db; color: white; border-radius: 6px;");
                }
            }
        }
    }
}

void MainWindow::iniciarPartidaManual() {
    QString alias = txtAlias->text().trimmed();
    if (alias.isEmpty()) {
        QMessageBox::warning(this, "Validacion", "Escribe tu alias antes de iniciar.");
        return;
    }

    modoManual.iniciar();
    lblJugador->setText("Jugador: " + alias);
    lblMovimientos->setText("Movimientos: 0");
    refrescarTablero();
    paginas->setCurrentIndex(1); // Cambiamos a la pantalla del tablero
}

void MainWindow::clicFicha(int f, int c) {
    if (modoManual.intentarMover(f, c)) {
        lblMovimientos->setText(QString("Movimientos: %1").arg(modoManual.getMovimientos()));
        refrescarTablero();

        if (modoManual.estaResuelto()) {
            QMessageBox::information(this, "Completado",
                                     QString("Ganaste en %1 movimientos.").arg(modoManual.getMovimientos()));
            paginas->setCurrentIndex(0);
        }
    }
}

void MainWindow::pedirSugerencia() {
    Puzzle8::Tablero siguiente;
    if (modoManual.obtenerSugerencia(siguiente)) {
        refrescarTablero(&siguiente);
    }
}