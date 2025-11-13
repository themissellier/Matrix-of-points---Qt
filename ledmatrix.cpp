#include "ledmatrix.h"
#include <QPainter>
#include <QPaintEvent>
#include "fontdata.h"

/* Constructor */
LedMatrix::LedMatrix(QWidget *parent)
    : QWidget(parent),
    text("Write your text here !"),      // Default text
    pos(0),                              // Starting text position: the left of the window
    ledColor(Qt::white),                 // Default LED color
    offLedColor(QColor(20,20,20)),       // Color for LEDs that are "off"
    backgroundColor(Qt::black),          // Background color
    scrollMode(0),                       // Default scroll mode: simple scroll
    ledSize(8),                          // Default LED pixel size
    scrollSpeed(50),                     // Default scroll speed (medium)
    direction(-1)                        // Default direction (text going to the left)
{
    timer = new QTimer(this); // Create the timer responsible for updating the animation

    // Connect the timer's timeout signal to a lambda that updates scrolling behavior
    connect(timer, &QTimer::timeout, this, [=]() {
        int textWidth = textPixelWidth(); // calculates the text width

        // If the text fits entirely in the window, just center it, no scrolling needed
        if (textWidth <= width()) {
            pos = (width() - textWidth) / 2;
            update();
            return;
        }

        int effectiveSpeed = qMax(scrollSpeed, 10); // Calculates effective speed factor (enforces a minimum)
        double speedFactor = effectiveSpeed / 5.0; // Adjust divisor to control scroll rate visually

        /* Scroll behavior depending on scrollMode */
        switch (scrollMode) {
        case 0: // SIMPLE SCROLLING (continuous left movement)
        {
            direction = -1; // Always scroll left
            pos += direction * qRound(speedFactor);
            if (pos < -textWidth) // When fully off-screen → restart from the right of the window
                pos = width();
            break;
        }

        case 1: // ROTATION MODE (loops seamlessly)
        {
            direction = -1; // always scroll to the left
            pos += direction * qRound(speedFactor);
            break;
        }


        case 2: // BOUNCE MODE (scrolls back and forth)
        {
            pos += direction * qRound(speedFactor);

            int rightLimit = width() - textWidth;   // right limit of scrolling
            int leftLimit = 0;                      // left limit of scrolling

            // Reverse direction when reaching edges
            if (pos > leftLimit) {
                pos = leftLimit;
                direction = -1;
            } else if (pos < rightLimit) {
                pos = rightLimit;
                direction = 1;
            }
            break;
        }
        }

        // Redraw the matrix
        update();
    });

    // Configure and start the timer with the appropriate interval
    timer->setInterval(speedToInterval(scrollSpeed));
    timer->start(speedToInterval(scrollSpeed));
}

/* paintEvent: draws the LED matrix */
void LedMatrix::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    // Fill the background
    painter.fillRect(rect(), backgroundColor);

    const int charWidth = 6;   // Font width in pixels (6 columns)
    const int charHeight = 8;  // Font height in pixels (8 rows)

    // Calculate number of visible LED columns and rows on screen
    int matrixCols = width() / ledSize;
    int matrixRows = charHeight;

    // Center vertically
    int yOffset = (height() - matrixRows * ledSize) / 2;

    // Convert position in pixels to LED columns
    int posCols = 0;
    if (ledSize > 0) {
        posCols = pos / ledSize; // Integer division
    }

    // Total number of columns required for all characters in text
    int totalTextCols = qMax(1, text.length()) * charWidth;

    // Loop through visible columns on screen
    for (int vcol = 0; vcol < matrixCols; ++vcol)
    {
        // Determine which column of text this visible column corresponds to
        int textCol = vcol - posCols;

        // Enable wrapping if in rotation mode
        bool useWrap;
        if (scrollMode == 1 && textPixelWidth()>width())
        {
            useWrap = 1;
        }
        else {
            useWrap = 0;
        }

        // Handle wrapping properly (both positive and negative)
        if (useWrap) {
            textCol %= totalTextCols;
            if (textCol < 0) {
                textCol += totalTextCols;
            }
        }


        const uint8_t *pattern = nullptr; // Pointer to character pixel data
        int colInChar = 0;                // Column inside a specific character
        int charIndex = 0;                // Index of character in string
        bool inRange = false;             // Whether column is within visible range

        if (!useWrap) {
            // Only display columns that belong to visible text (no wrap)
            if (textCol >= 0 && textCol < totalTextCols) {
                inRange = true;
            }
        } else {
            // With wrap, always considered in range
            inRange = true;
        }

        if (inRange) {
            // Determine character index and column within character
            charIndex = textCol / charWidth;
            colInChar = textCol % charWidth;
            pattern = getCharPattern(text[charIndex].toLatin1()); // Retrieve bitmap pattern
        }

        /* Draw LEDs column by column */
        for (int row = 0; row < matrixRows; ++row)
        {
            bool on = false;
            if (inRange && pattern != nullptr) {
                // Check if specific bit is set for this pixel
                on = (pattern[colInChar] & (1 << row));
            } else {
                on = false;
            }

            // Draws LED (filled circle)
            painter.setBrush(on ? ledColor : offLedColor);
            painter.setPen(Qt::NoPen);
            painter.drawEllipse(
                vcol * ledSize + 0.5,         // X position
                yOffset + row * ledSize + 0.5, // Y position
                ledSize - 2,                   // Width
                ledSize - 2                    // Height
                );
        }
    }
}

/* Calculates total pixel width of text in screen pixels */
int LedMatrix::textPixelWidth() const
{
    const int charWidth = 6;
    return text.length() * charWidth * ledSize;
}

/* resizeEvent: emitted when the widget is resized */
void LedMatrix::resizeEvent(QResizeEvent *event)
{
    emit resized(); // Notify parent window
    QWidget::resizeEvent(event);
}

/* Converts scroll speed (10..100) into timer interval (ms)
 * Higher speed → shorter interval (faster update) */
int LedMatrix::speedToInterval(int speed) const {
    return 101 - speed; // speed=1 → interval=100ms, speed=100 → interval=1ms
}
