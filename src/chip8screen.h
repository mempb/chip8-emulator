#ifndef CHIP8SCREEN_H
#define CHIP8SCREEN_H

#include <QWidget>
#include <QTimer>
#include "chip8.h"

class Chip8Screen : public QWidget {
    Q_OBJECT                        // required macro for any QObject with signals/slots

public:
    Chip8Screen(Chip8 *chip, QWidget *parent = nullptr);
    bool loadRom(const QString &path);   // reset + load, called by the menu
    bool reset();                        // reload the current ROM
    void setPaused(bool paused);         // stop/start the emulation timer

protected:
    void paintEvent(QPaintEvent *event) override;   // Qt calls this to redraw
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

private slots:
    void tick();                    // runs one batch of cycles, called by the timer

private:
    Chip8 *c;                       // pointer to the emulator state (owned by main)
    QString currentRomPath;         // last ROM loaded successfully (for Reset)
    QTimer *timer;                  // drives the emulation loop
    uint8_t hold[64 * 32] = {};     // ticks left to stay lit after a pixel turns off (hides flicker)
};

#endif