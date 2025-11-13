#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "ledmatrix.h"
#include <QMenu>
#include <QAction>
#include <QToolBar>
#include <QPushButton>
#include <QSlider>
#include <QLabel>
#include <QComboBox>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr); // no parent for MainWindow

protected:
    void keyPressEvent(QKeyEvent *event) override;  // To handle Esc key when hidden UI

private slots:
    // set the pen color to different colors to display the text in colors
    void setPenColorRed();
    void setPenColorGreen();
    void setPenColorBlue();
    void setPenColorYellow();

    void setLedSize(int newLedSize);    // sets the LED Size
    void toggleUIVisibility();          // hides/shows the UI

private:
    LedMatrix *ledMatrix; // Central widget

    /* Menu */
    void createActions();           // creates the actions for the menu
    void createMenus();             // creates the menu
    QMenu *fileMenu;                // the "File" Menu
    QMenu *optionsMenu;             // the "Options" Menu

    QAction *exit;                  // to exit the window in the menu
    QAction *textAction;            // to change the text in the menu
    QAction *ledSizeAction;         // to resize the LEDs in the menu
    QAction *ledColorAction;        // to change the LED color in the menu
    QAction *backgroundColorAction; // to change the background color in the menu
    QAction *speedAction;           // to change the scroll speed in the menu
    QAction *modeAction;            // to change the scroll mode in the menu

    /* Toolbar */
    void createToolBar();           // creates the toolbar
    QToolBar *toolBar;              // pointer on the toolbar

    QPushButton *redButton;         // the red button of the toolbar
    QPushButton *greenButton;       // the green button of the toolbar
    QPushButton *blueButton;        // the blue button of the toolbar
    QPushButton *yellowButton;      // the yellow button of the toolbar

    QSlider *ledSizeSlider;         // the LED size slider of the toolbar
    QLabel  *ledSizeLabel;          // the label of the LED size slider of the toolbar
    QSlider *scrollSpeedSlider;     // the scroll speed slider of the toolbar
    QLabel  *scrollSpeedLabel;      // the label of the scroll speed slider of the toolbar
    QComboBox *scrollModeBox;       // the box to change the scroll mode in the toolbar
    QPushButton *pauseButton;       // the "Pause" button of the toolbar
    QLineEdit *textEdit;            // the box to edit the displayed text in the toolbar
    QAction *toggleUIAction;        // To hide/show the menu
    QPushButton *toggleUIButton;    // To hide/show the toolbar
};

#endif // MAINWINDOW_H
