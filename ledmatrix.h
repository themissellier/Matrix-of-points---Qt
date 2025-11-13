#ifndef LEDMATRIX_H
#define LEDMATRIX_H

#include <QWidget>
#include <QTimer>
#include <QColor>
#include <QString>
#include <QPaintEvent>

class LedMatrix : public QWidget
{
    Q_OBJECT

public:
    explicit LedMatrix(QWidget *parent = nullptr);

    QString text;           // Text to display
    int pos;                // Position of the left of the text
    QColor ledColor;        // LED color
    QColor offLedColor;     // Off LED color
    QColor backgroundColor; // Background color
    int scrollMode;         // scroll mode, 0: Simple / 1: Rotation / 2: Bounce
    int ledSize;            // LED size in screen pixels
    int scrollSpeed;        // scroll speed, 10 = slowest, 100 = fastest
    int direction;          // For bounce mode: direction = -1 = to the left, direction = 1 = to the right
    QTimer *timer;          // Timer for animation of the text

    void paintEvent(QPaintEvent *event) override;   // draws the matrix of points/LED
    int textPixelWidth() const;                     // calculates the text pixel width in screen pixels
    void resizeEvent(QResizeEvent *event) override; // helps control the size of the text compared to the size of the window
    int speedToInterval(int speed) const;           // converts speed (10..100) into timer interval

signals:
    void resized(); // signal window resized
};

#endif // LEDMATRIX_H
