#include "MainWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QMessageBox>
#include <stdexcept>
#include <cstdlib>
#include <ctime>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent), esModoManual(true) {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    setWindowTitle("8-Puzzle - Paso 3 (Manual + Inteligente)");
    resize(480, 540);

    paginas = new QStackedWidget(this);
    setCentralWidget(paginas);

    // Timer para reproducir paso a paso la solucion de A* sin congelar la interfaz
    timerAuto = new QTimer(this);
    connect(timerAuto, &QTimer::timeout, this, &MainWindow::avanzarPasoAuto);

    armarPaginaMenu();              // Indice 0
    armarPaginaJuego();             // Indice 1
    armarPaginaConfigInteligente(); // Indice 2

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

    QPushButton* btnManual = new QPushButton("Modo Manual", pagMenu);
    QPushButton* btnIntel = new QPushButton("Modo Inteligente (A*)", pagMenu);
    btnManual->setMinimumHeight(42);
    btnIntel->setMinimumHeight(42);

    lay->addWidget(titulo);
    lay->addWidget(txtAlias);
    lay->addWidget(btnManual);
    lay->addWidget(btnIntel);
    lay->addStretch();

    connect(btnManual, &QPushButton::clicked, this, &MainWindow::iniciarPartidaManual);
    connect(btnIntel, &QPushButton::clicked, this, &MainWindow::abrirConfigInteligente);

    paginas->addWidget(pagMenu);
}

void MainWindow::armarPaginaJuego() {
    QWidget* pagJuego = new QWidget(this);
    QVBoxLayout* layPrincipal = new QVBoxLayout(pagJuego);

    QHBoxLayout* barraInfo = new QHBoxLayout();
    lblJugador = new QLabel("Modo: -", pagJuego);
    lblMovimientos = new QLabel("Movimientos: 0", pagJuego);
    barraInfo->addWidget(lblJugador);
    barraInfo->addStretch();
    barraInfo->addWidget(lblMovimientos);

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

    QHBoxLayout* barraBotones = new QHBoxLayout();
    btnNuevo = new QPushButton("Mezclar Nuevo", pagJuego);
    btnPista = new QPushButton("Sugerir Jugada (A*)", pagJuego);
    btnPaso = new QPushButton("Siguiente Paso", pagJuego);
    QPushButton* btnMenu = new QPushButton("Menu", pagJuego);

    barraBotones->addWidget(btnNuevo);
    barraBotones->addWidget(btnPista);
    barraBotones->addWidget(btnPaso);
    barraBotones->addWidget(btnMenu);

    connect(btnNuevo, &QPushButton::clicked, this, &MainWindow::iniciarPartidaManual);
    connect(btnPista, &QPushButton::clicked, this, &MainWindow::pedirSugerencia);
    connect(btnPaso, &QPushButton::clicked, this, &MainWindow::avanzarPasoAuto);
    connect(btnMenu, &QPushButton::clicked, this, [this]() {
        timerAuto->stop();
        paginas->setCurrentIndex(0);
    });

    layPrincipal->addLayout(barraInfo);
    layPrincipal->addLayout(grid);
    layPrincipal->addLayout(barraBotones);

    paginas->addWidget(pagJuego);
}

void MainWindow::armarPaginaConfigInteligente() {
    QWidget* pagConfig = new QWidget(this);
    QVBoxLayout* lay = new QVBoxLayout(pagConfig);

    QLabel* instruccion = new QLabel(
        "Configura el tablero inicial y el tablero meta (0 = espacio vacio, numeros 0..8 sin repetir):", pagConfig);
    instruccion->setWordWrap(true);

    QHBoxLayout* filaGrids = new QHBoxLayout();
    QGroupBox* boxIni = new QGroupBox("Tablero Inicial", pagConfig);
    QGroupBox* boxMeta = new QGroupBox("Tablero Meta", pagConfig);
    QGridLayout* gIni = new QGridLayout(boxIni);
    QGridLayout* gMeta = new QGridLayout(boxMeta);

    // Ejemplo precargado del PDF del proyecto
    int ejInicio[3][3] = {{1, 3, 0}, {6, 2, 4}, {8, 7, 5}};
    int ejMeta[3][3]   = {{1, 2, 3}, {4, 5, 6}, {7, 8, 0}};

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            spinInicio[i][j] = new QSpinBox(boxIni);
            spinInicio[i][j]->setRange(0, 8);
            spinInicio[i][j]->setValue(ejInicio[i][j]);
            gIni->addWidget(spinInicio[i][j], i, j);

            spinMeta[i][j] = new QSpinBox(boxMeta);
            spinMeta[i][j]->setRange(0, 8);
            spinMeta[i][j]->setValue(ejMeta[i][j]);
            gMeta->addWidget(spinMeta[i][j], i, j);
        }
    }

    filaGrids->addWidget(boxIni);
    filaGrids->addWidget(boxMeta);

    QHBoxLayout* filaBotones = new QHBoxLayout();
    QPushButton* btnResolver = new QPushButton("Resolver Paso a Paso", pagConfig);
    QPushButton* btnCancelar = new QPushButton("Volver", pagConfig);
    filaBotones->addWidget(btnResolver);
    filaBotones->addWidget(btnCancelar);

    connect(btnResolver, &QPushButton::clicked, this, &MainWindow::iniciarPartidaInteligente);
    connect(btnCancelar, &QPushButton::clicked, this, [this]() { paginas->setCurrentIndex(0); });

    lay->addWidget(instruccion);
    lay->addLayout(filaGrids);
    lay->addLayout(filaBotones);

    paginas->addWidget(pagConfig);
}

void MainWindow::refrescarTablero(const Puzzle8::Tablero& t, const Puzzle8::Tablero* sugerencia) {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            int val = t.getValor(i, j);
            if (val == 0) {
                botones[i][j]->setText("");
                botones[i][j]->setStyleSheet("background-color: #2c3e50; border-radius: 6px;");
            } else {
                botones[i][j]->setText(QString::number(val));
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

    esModoManual = true;
    modoManual.iniciar();
    lblJugador->setText("Jugador: " + alias);
    lblMovimientos->setText("Movimientos: 0");

    // Mostrar botones del modo manual y ocultar el de paso automatico
    btnNuevo->setVisible(true);
    btnPista->setVisible(true);
    btnPaso->setVisible(false);

    refrescarTablero(modoManual.getActual());
    paginas->setCurrentIndex(1);
}

void MainWindow::clicFicha(int f, int c) {
    if (!esModoManual) return;

    if (modoManual.intentarMover(f, c)) {
        lblMovimientos->setText(QString("Movimientos: %1").arg(modoManual.getMovimientos()));
        refrescarTablero(modoManual.getActual());

        if (modoManual.estaResuelto()) {
            QMessageBox::information(this, "Completado",
                                     QString("Ganaste en %1 movimientos.").arg(modoManual.getMovimientos()));
            paginas->setCurrentIndex(0);
        }
    }
}

void MainWindow::pedirSugerencia() {
    if (!esModoManual) return;
    Puzzle8::Tablero siguiente;
    if (modoManual.obtenerSugerencia(siguiente)) {
        refrescarTablero(modoManual.getActual(), &siguiente);
    }
}

void MainWindow::abrirConfigInteligente() {
    paginas->setCurrentIndex(2);
}

void MainWindow::iniciarPartidaInteligente() {
    int mIni[3][3], mMeta[3][3];
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            mIni[i][j] = spinInicio[i][j]->value();
            mMeta[i][j] = spinMeta[i][j]->value();
        }
    }

    try {
        Puzzle8::Tablero tIni(mIni);
        Puzzle8::Tablero tMeta(mMeta);

        if (!tIni.esResolubleHacia(tMeta)) {
            QMessageBox::critical(this, "Sin solucion",
                                  "Esa configuracion inicial no puede llegar a esa meta (distinta paridad de inversiones).");
            return;
        }

        esModoManual = false;
        modoInteligente.configurar(tIni, tMeta);
        if (!modoInteligente.resolver()) {
            QMessageBox::warning(this, "Aviso", "No se encontro traza de solucion.");
            return;
        }

        lblJugador->setText("Modo Inteligente (A* Manhattan)");
        lblMovimientos->setText(QString("Paso: 0 / %1").arg(modoInteligente.getTotalPasos() - 1));

        btnNuevo->setVisible(false);
        btnPista->setVisible(false);
        btnPaso->setVisible(true);

        refrescarTablero(modoInteligente.getActual());
        paginas->setCurrentIndex(1);
        timerAuto->start(550); // Avanza un paso cada 550 ms
    } catch (const std::exception& ex) {
        QMessageBox::warning(this, "Datos invalidos", ex.what());
    }
}

void MainWindow::avanzarPasoAuto() {
    if (modoInteligente.avanzarPaso()) {
        lblMovimientos->setText(QString("Paso: %1 / %2")
                                    .arg(modoInteligente.getPasoActual())
                                    .arg(modoInteligente.getTotalPasos() - 1));
        refrescarTablero(modoInteligente.getActual());
    } else {
        timerAuto->stop();
    }
}