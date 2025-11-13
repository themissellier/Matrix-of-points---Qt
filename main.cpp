#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv); // Create the Qt application (handles event loop, GUI, etc.)
    MainWindow w;               // Create the main window of the program
    w.setWindowTitle("Matrix of points - Thémis SELLIER"); // Set the title of the window
    w.show();                   // Display the main window on screen
    return a.exec();            // Start the Qt event loop (keeps the app running)
}
