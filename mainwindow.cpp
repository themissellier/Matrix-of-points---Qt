#include "mainwindow.h"

#include <QMenu>
#include <QMenuBar>
#include <QAction>
#include <QInputDialog>
#include <QColorDialog>
#include <QStringList>
#include <QToolBar>
#include <QLineEdit>
#include <QPushButton>
#include <QSlider>
#include <QLabel>
#include <QComboBox>
#include <QKeyEvent>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // Set minimum window size to ensure UI and matrix are visible
    int minHeight = 8 * 3 + 50 + 10; // characterHeight * minPixelSize + toolbar/menu + margin
    int minWidth  = 100; // minimum width
    setMinimumSize(minWidth, minHeight);

    // Create LED matrix widget (central part of the window)
    ledMatrix = new LedMatrix(this);
    setCentralWidget(ledMatrix);

    // Create actions, menus, and toolbar
    createActions();
    createMenus();
    createToolBar();
}

void MainWindow::createActions()
{
    // Exit action
    exit = new QAction("Exit", this);
    connect(exit, &QAction::triggered, this, &MainWindow::close);

    // Change text action
    textAction = new QAction("Change text",this);
    connect(textAction, &QAction::triggered, this, [this]() {
        bool ok;
        // Ask user for a new text
        QString newText = QInputDialog::getText(this, "Text", "Enter text:",
                                                QLineEdit::Normal, ledMatrix->text, &ok);
        if(ok) {
            ledMatrix->text = newText;
            textEdit->setText(newText); // Update toolbar text field as well
            ledMatrix->pos = 0;         // Reset text position
            ledMatrix->update();        // Redraw matrix
        }
    });

    // Change LED pixel size
    ledSizeAction = new QAction("Pixel Size", this);
    connect(ledSizeAction, &QAction::triggered, this, [=]() {
        bool ok;

        // Open dialog to get new pixel size value
        int newPixelSize = QInputDialog::getInt(this, "Pixel size",
                                                QString("Enter pixel size (min 3, max %1):").arg(ledSizeSlider->maximum()),
                                                ledMatrix->ledSize, 3, ledSizeSlider->maximum(), 1, &ok);

        if (ok) {
            ledMatrix->ledSize = newPixelSize; // Update LED size
            ledSizeSlider->setValue(newPixelSize);    // Update slider position
            ledMatrix->update();               // Redraw LED matrix
        }
    });

    // Change LED color
    ledColorAction = new QAction("LED color", this);
    connect(ledColorAction, &QAction::triggered, this, [this]() {
        QColor color = QColorDialog::getColor(ledMatrix->ledColor, this);
        if(color.isValid()) ledMatrix->ledColor = color;
    });

    // Change background color
    backgroundColorAction = new QAction("Background color", this);
    connect(backgroundColorAction, &QAction::triggered, this, [this]() {
        QColor color = QColorDialog::getColor(ledMatrix->backgroundColor, this);
        if(color.isValid())
        {
            ledMatrix->backgroundColor = color;

            // Adjust off LED color depending on background brightness
            double luminance = 0.299 * color.red() + 0.587 * color.green() + 0.114 * color.blue();

            int delta;
            if (luminance > 128) {
                delta = -20; // darken
            }
            else
            {
                delta = 20; // lighten
            }

            // Clamp RGB values to valid range
            int r = std::clamp(color.red() + delta, 0, 255);
            int g = std::clamp(color.green() + delta, 0, 255);
            int b = std::clamp(color.blue() + delta, 0, 255);

            ledMatrix->offLedColor = QColor(r, g, b);
        }
        ledMatrix->update();
    });

    // Change scroll speed
    speedAction = new QAction("Scroll speed", this);
    connect(speedAction, &QAction::triggered, this, [this]() {
        bool ok;
        // Ask user for new scroll speed
        int newSpeed = QInputDialog::getInt(this, "Speed", "Enter scroll speed (min 10, max 100):",
                                            ledMatrix->scrollSpeed, 10, 100, 1, &ok);
        if (ok) {
            ledMatrix->scrollSpeed = newSpeed;
            scrollSpeedSlider->setValue(newSpeed);
            ledMatrix->update();
        }
    });

    // Change scroll mode (Simple / Rotation / Bounce)
    modeAction = new QAction("Scroll mode", this);
    connect(modeAction, &QAction::triggered, this, [this]() {
        QStringList modes = {"Simple", "Rotation", "Bounce"};
        bool ok;
        QString mode = QInputDialog::getItem(this, "Scroll mode", "Select mode:", modes, ledMatrix->scrollMode, false, &ok);
        if(ok) ledMatrix->scrollMode = modes.indexOf(mode);
        scrollModeBox->setCurrentIndex(ledMatrix->scrollMode);
    });

    // Hide/Show UI
    toggleUIAction = new QAction("Hide UI", this);
    connect(toggleUIAction, &QAction::triggered, this, &MainWindow::toggleUIVisibility);
}

void MainWindow::createMenus()
{
    // ----- File Menu -----
    fileMenu = new QMenu(tr("&File"), this);
    fileMenu->addAction(exit);

    // ----- Options Menu -----
    optionsMenu = new QMenu(tr("&Options"), this);
    optionsMenu->addAction(textAction);
    optionsMenu->addAction(ledSizeAction);
    optionsMenu->addAction(ledColorAction);
    optionsMenu->addAction(backgroundColorAction);
    optionsMenu->addAction(speedAction);
    optionsMenu->addAction(modeAction);

    // ----- View Menu -----
    QMenu *viewMenu = new QMenu(tr("&View"), this);
    viewMenu->addAction(toggleUIAction);

    // Add menus to menu bar
    menuBar()->addMenu(fileMenu);
    menuBar()->addMenu(optionsMenu);
    menuBar()->addMenu(viewMenu);
}

void MainWindow::createToolBar()
{
    toolBar = new QToolBar(tr("Controls"), this);
    addToolBar(toolBar);

    // -------- Color buttons (red, green, blue, yellow) --------
    redButton = new QPushButton;
    greenButton = new QPushButton;
    blueButton = new QPushButton;
    yellowButton = new QPushButton;

    // Set size for all color buttons
    QSize buttonSize(24, 24);
    redButton->setFixedSize(buttonSize);
    greenButton->setFixedSize(buttonSize);
    blueButton->setFixedSize(buttonSize);
    yellowButton->setFixedSize(buttonSize);

    // Set button colors
    QPalette pal;
    pal.setColor(QPalette::Button, QColor(255, 0, 0));  redButton->setPalette(pal);
    pal.setColor(QPalette::Button, QColor(0, 255, 0));  greenButton->setPalette(pal);
    pal.setColor(QPalette::Button, QColor(0, 0, 255));  blueButton->setPalette(pal);
    pal.setColor(QPalette::Button, QColor(255, 255, 0)); yellowButton->setPalette(pal);

    // Add color buttons to toolbar
    toolBar->addWidget(redButton);
    toolBar->addWidget(greenButton);
    toolBar->addWidget(blueButton);
    toolBar->addWidget(yellowButton);

    // Connect color buttons to functions
    connect(redButton, &QPushButton::clicked, this, &MainWindow::setPenColorRed);
    connect(greenButton, &QPushButton::clicked, this, &MainWindow::setPenColorGreen);
    connect(blueButton, &QPushButton::clicked, this, &MainWindow::setPenColorBlue);
    connect(yellowButton, &QPushButton::clicked, this, &MainWindow::setPenColorYellow);

    toolBar->addSeparator();

    // -------- Text input field --------
    toolBar->addSeparator();
    toolBar->addWidget(new QLabel("Text:"));

    textEdit = new QLineEdit(this);
    textEdit->setText(ledMatrix->text);
    textEdit->setFixedWidth(200);
    toolBar->addWidget(textEdit);

    // Update text dynamically when changed by user
    connect(textEdit, &QLineEdit::textChanged, this, [=](const QString &newText){
        ledMatrix->text = newText;
        ledMatrix->pos = 0; // Reset position
        ledMatrix->update();
    });

    // -------- Pixel size slider + label --------
    ledSizeSlider = new QSlider(Qt::Horizontal, this);
    ledSizeLabel = new QLabel(QString::number(ledMatrix->ledSize), this);
    ledSizeLabel->setFixedWidth(30);

    int charHeight = 8;
    int margin = 4;
    int maxPixelSize = qMax(3, (ledMatrix->height() - margin) / charHeight);

    ledSizeSlider->setRange(3, maxPixelSize);
    ledSizeSlider->setValue(ledMatrix->ledSize);
    ledSizeSlider->setFixedWidth(100);

    toolBar->addWidget(new QLabel("Pixel size:"));
    toolBar->addWidget(ledSizeSlider);
    toolBar->addWidget(ledSizeLabel);

    // Update LED size when slider moves
    connect(ledSizeSlider, &QSlider::valueChanged, this, [=](int value){
        ledMatrix->ledSize = value;
        ledSizeLabel->setText(QString::number(value));
        ledMatrix->update();
    });

    // -------- Scroll speed slider + label --------
    scrollSpeedSlider = new QSlider(Qt::Horizontal, this);
    scrollSpeedLabel = new QLabel(QString::number(ledMatrix->scrollSpeed), this);
    scrollSpeedLabel->setFixedWidth(40);

    scrollSpeedSlider->setRange(10, 100);
    scrollSpeedSlider->setValue(ledMatrix->scrollSpeed);
    scrollSpeedSlider->setFixedWidth(100);

    toolBar->addWidget(new QLabel("Speed:"));
    toolBar->addWidget(scrollSpeedSlider);
    toolBar->addWidget(scrollSpeedLabel);

    // Update scroll speed
    connect(scrollSpeedSlider, &QSlider::valueChanged, this, [=](int value){
        int effectiveSpeed = qMax(value, 10);  // Ensure minimum speed
        ledMatrix->scrollSpeed = effectiveSpeed;
        scrollSpeedLabel->setText(QString::number(effectiveSpeed));
    });

    // -------- Scroll mode combo box --------
    toolBar->addSeparator();
    scrollModeBox = new QComboBox(this);
    scrollModeBox->addItems({"Simple", "Rotation", "Bounce"});
    scrollModeBox->setCurrentIndex(ledMatrix->scrollMode);
    toolBar->addWidget(new QLabel("Mode:"));
    toolBar->addWidget(scrollModeBox);

    connect(scrollModeBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [=](int index){
        ledMatrix->scrollMode = index;
    });

    // -------- Pause/Resume button --------
    toolBar->addSeparator();
    pauseButton = new QPushButton("Pause", this);
    toolBar->addWidget(pauseButton);

    connect(pauseButton, &QPushButton::clicked, this, [=]() {
        if (ledMatrix->timer->isActive()) {
            ledMatrix->timer->stop();
            pauseButton->setText("Resume");
        } else {
            ledMatrix->timer->start();
            pauseButton->setText("Pause");
        }
    });

    // -------- Update LED size slider maximum when window resized --------
    connect(ledMatrix, &LedMatrix::resized, this, [=]() {
        int newMax = qMax(3, (ledMatrix->height() - margin) / charHeight);
        ledSizeSlider->setMaximum(newMax);

        if (ledMatrix->ledSize > newMax) {
            ledMatrix->ledSize = newMax;
            ledSizeSlider->setValue(newMax);
            ledSizeLabel->setText(QString::number(newMax));
            ledMatrix->update();
        }
    });

    toolBar->addSeparator();

    // -------- Button to toggle UI visibility --------
    toggleUIButton = new QPushButton("Hide UI", this);
    toolBar->addWidget(toggleUIButton);

    connect(toggleUIButton, &QPushButton::clicked, this, &MainWindow::toggleUIVisibility);
}

// ---- Set LED color to red ----
void MainWindow::setPenColorRed() {
    ledMatrix->ledColor = Qt::red;
    ledMatrix->update();
}

// ---- Set LED color to green ----
void MainWindow::setPenColorGreen() {
    ledMatrix->ledColor = Qt::green;
    ledMatrix->update();
}

// ---- Set LED color to blue ----
void MainWindow::setPenColorBlue() {
    ledMatrix->ledColor = Qt::blue;
    ledMatrix->update();
}

// ---- Set LED color to yellow ----
void MainWindow::setPenColorYellow() {
    ledMatrix->ledColor = Qt::yellow;
    ledMatrix->update();
}

void MainWindow::setLedSize(int newLedSize) {
    ledMatrix->ledSize = newLedSize;
}

// ---- Toggle visibility of menu bar and toolbar ----
void MainWindow::toggleUIVisibility()
{
    bool currentlyVisible = menuBar()->isVisible();

    menuBar()->setVisible(!currentlyVisible);
    toolBar->setVisible(!currentlyVisible);
}

// ---- Handle Escape key to show hidden UI ----
void MainWindow::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape) {
        if (!menuBar()->isVisible()) {
            menuBar()->setVisible(true);
            toolBar->setVisible(true);
        }
    }
    QMainWindow::keyPressEvent(event);
}
