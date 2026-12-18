#include <time.h>
#include <cstdlib>
#include <QApplication>
#include "chip8.h"
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    // Chip-8
    Chip8 c;
    chip8_init(&c);
    srand(time(NULL));

    // Qt
    QApplication app(argc, argv);
    MainWindow window(&c);       // widget owns the display + cycle timer
    window.show();
    return app.exec();
}