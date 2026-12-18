#include "mainwindow.h"
#include <QMenuBar>
#include <QFileDialog>
#include <QMessageBox>

MainWindow::MainWindow(Chip8 *chip, QWidget *parent)
    : QMainWindow(parent), c(chip)
{
    screen = new Chip8Screen(c, this);
    setCentralWidget(screen);           // emulator fills the window body

    QMenu *fileMenu = menuBar()->addMenu("File");
    QAction *openAction = fileMenu->addAction("Open ROM...");
    connect(openAction, &QAction::triggered, this, &MainWindow::openRom);

    pauseAction = fileMenu->addAction("Pause");
    pauseAction->setCheckable(true);
    pauseAction->setShortcut(Qt::Key_P);
    connect(pauseAction, &QAction::toggled, this, [this](bool paused) {
        screen->setPaused(paused);
        pauseAction->setText(paused ? "Resume" : "Pause");
    });

    QAction *resetAction = fileMenu->addAction("Reset");
    resetAction->setShortcut(Qt::Key_F5);
    connect(resetAction, &QAction::triggered, this, &MainWindow::resetRom);

    fileMenu->addSeparator();
    QAction *exitAction = fileMenu->addAction("Exit");
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

    setWindowTitle("CHIP-8");
}

void MainWindow::openRom()
{
    QString path = QFileDialog::getOpenFileName(
        this, "Open ROM", "roms", "CHIP-8 ROMs (*.ch8 *.c8);;All Files (*)");

    if (!path.isEmpty()) {
        pauseAction->setChecked(false);     // a new ROM always starts running
        if (!screen->loadRom(path))     // reset + load the picked ROM
            QMessageBox::warning(this, "Load failed", "Could not load ROM (missing, or larger than 3584 bytes).");
    }
}

void MainWindow::resetRom()
{
    pauseAction->setChecked(false);     // reset always starts running
    screen->reset();
}