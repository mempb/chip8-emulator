#include "chip8screen.h"
#include <QPainter>
#include <QString>
#include <QKeyEvent>

// how big each CHIP-8 pixel is drawn, in real screen pixels
static const int SCALE = 10;

Chip8Screen::Chip8Screen(Chip8 *chip, QWidget *parent) : QWidget(parent), c(chip)
{
    setFixedSize(64 * SCALE, 32 * SCALE);   // 640x320 window
    setWindowTitle("CHIP-8");

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &Chip8Screen::tick);    
    timer->start(2);                        // fire ~every 2ms → ~500 cycles/sec

    setFocusPolicy(Qt::StrongFocus);
}

void Chip8Screen::tick()
{
    chip8_cycle(c);                         // run one instruction

    if (c->draw_flag) {
        c->draw_flag = 0;
        update();                           // ask Qt to repaint (calls paintEvent)
    }
}

void Chip8Screen::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.fillRect(rect(), Qt::black);    // clear background

    painter.setBrush(Qt::white);
    for (int y = 0; y < 32; y++) {
        for (int x = 0; x < 64; x++) {
            if (c->display[y * 64 + x]) {
                painter.fillRect(x * SCALE, y * SCALE, SCALE, SCALE, Qt::white);
            }
        }
    }
}

void Chip8Screen::loadRom(const QString &path)
{
    timer->stop();                          // pause while we swap
    chip8_init(c);                          // reset all state
    chip8_load_rom(c, path.toUtf8().constData());  // QString → C string
    update();                               // clear the old screen
    timer->start(2);                        // resume
}

static int mapKey(int qtKey)
{
    switch (qtKey)
    {
        case Qt::Key_1: return 0x1;
        case Qt::Key_2: return 0x2;
        case Qt::Key_3: return 0x3;
        case Qt::Key_4: return 0xC;
        case Qt::Key_Q: return 0x4;
        case Qt::Key_W: return 0x5;
        case Qt::Key_E: return 0x6;
        case Qt::Key_R: return 0xD;
        case Qt::Key_A: return 0x7;
        case Qt::Key_S: return 0x8;
        case Qt::Key_D: return 0x9;
        case Qt::Key_F: return 0xE;
        case Qt::Key_Z: return 0xA;
        case Qt::Key_X: return 0x0;
        case Qt::Key_C: return 0xB;
        case Qt::Key_V: return 0xF;
        default: return -1;
    }
}

void Chip8Screen::keyPressEvent(QKeyEvent *event)
{
    int key = mapKey(event->key());
    if (key != -1) c->keypad[key] = 1;
}

void Chip8Screen::keyReleaseEvent(QKeyEvent *event)
{
    int key = mapKey(event->key());
    if (key != -1) c->keypad[key] = 0;
}