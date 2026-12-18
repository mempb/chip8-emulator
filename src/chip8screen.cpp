#include "chip8screen.h"
#include <QPainter>
#include <QString>
#include <QKeyEvent>
#include <cstring>

// how big each CHIP-8 pixel is drawn, in real screen pixels
static const int SCALE = 10;

// Timer 
static const int TICK_MS = 1000 / 60;   // 16ms
static const int CYCLES_PER_TICK = 10;  // about 600 instructions per second
static const int HOLD_TICKS = 3;        // ticks a pixel stays lit after turning off (hides flicker)

Chip8Screen::Chip8Screen(Chip8 *chip, QWidget *parent) : QWidget(parent), c(chip)
{
    setFixedSize(64 * SCALE, 32 * SCALE);   // 640x320 window
    setWindowTitle("CHIP-8");

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &Chip8Screen::tick);    
    timer->setTimerType(Qt::PreciseTimer);
    timer->start(TICK_MS);

    setFocusPolicy(Qt::StrongFocus);
}

void Chip8Screen::tick()
{
    for (int i = 0; i < CYCLES_PER_TICK; i++)
    {
        chip8_cycle(c);  // run one instruction
        c->draw_flag = 0;
    }

    if (c->delay_timer > 0)
        c->delay_timer --;

    if (c->sound_timer > 0)
        c->sound_timer --;

    // lit pixels reload the hold counter, unlit ones count down
    bool changed = false;
    for (int i = 0; i < 64 * 32; i++)
    {
        bool wasVisible = hold[i] > 0;
        if (c->display[i])
            hold[i] = HOLD_TICKS;
        else if (hold[i] > 0)
            hold[i]--;

        if (wasVisible != (hold[i] > 0))
            changed = true;
    }

    if (changed)
        update();
}

void Chip8Screen::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.fillRect(rect(), Qt::black);    // clear background

    for (int y = 0; y < 32; y++) {
        for (int x = 0; x < 64; x++) {
            if (hold[y * 64 + x] > 0) {
                painter.fillRect(x * SCALE, y * SCALE, SCALE, SCALE, Qt::white);
            }
        }
    }
}

bool Chip8Screen::loadRom(const QString &path)
{
    timer->stop();                          // pause while we swap
    chip8_init(c);                          // reset all state
    memset(hold, 0, sizeof(hold));          // clear hold buffer so old frame doesn't linger
    bool ok = chip8_load_rom(c, path.toUtf8().constData());  // QString → C string
    if (ok)
        currentRomPath = path;
    update();                               // clear the old screen
    timer->start(TICK_MS);                  // resume
    return ok;
}

bool Chip8Screen::reset()
{
    if (currentRomPath.isEmpty())
        return false;                       // nothing loaded yet
    return loadRom(currentRomPath);
}

void Chip8Screen::setPaused(bool paused)
{
    if (paused)
        timer->stop();
    else
        timer->start(TICK_MS);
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