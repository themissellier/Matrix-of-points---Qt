## 🔴 LED Dot Matrix Text Display (C++ + Qt)

This project is a customizable LED matrix to display text. It is built with C++ and Qt.
It simulates a 6×8 LED font and allows smooth scrolling text animations with several visual customization options.

---

## 📸 Preview

✅ Custom text display

✅ Smooth scrolling animation

✅ Adjustable LED size, color, speed, and background

✅ Multiple scrolling modes (Simple, Rotation, Bounce)


<p align="center">
  <img src="matrixOfPoints.jpg" alt="Matrix of points" width="50%">
</p>

---

## 🎮 Features

✅ Display any text using a 6×8 dot-matrix bitmap font

✅ Multiple scroll modes:

* *Simple* (continuous left scroll)

* *Rotation* (wraps text seamlessly)

* *Bounce* (back-and-forth movement)

✅ Color settings:

* LED color

* Background color

* Automatic contrast for “OFF” LEDs

✅ Real-time controls from the toolbar:

* Change text live

* LED pixel size slider

* Scroll speed slider

* Scroll mode selector

* Pause / Resume animation

* Hide or show UI for clean full-screen display

✅ Keyboard support:

* *ESC* reveals UI if hidden

✅ Fully resizable window:

* Pixel size auto-adjusts to fit the available area

---

## 🧠 How It Works

* The *`fontdata.h`* file contains a bitmap font (6×8 per character).

* Each character is drawn LED-by-LED using circles (`QPainter::drawEllipse`) depending on the font bitmap bits.

* A *QTimer* controls animation:

  * On every timeout, the text position shifts

  * The widget repaints itself (`paintEvent`)

* Different scrolling behaviors are handled in the timer logic:

  * Simple: moves left until off-screen, then restarts

  * Rotation: wraps around infinitely

  * Bounce: reverses direction on screen edges

---

## 🚀 Technologies Used

* C++

* Qt Widgets (QMainWindow, QWidget, QPainter, QTimer, QToolBar…)

---

## 📁 Project Structure

```
DotMatrixDisplay/
 ├── main.cpp
 ├── mainwindow.h / mainwindow.cpp
 ├── ledmatrix.h / ledmatrix.cpp
 ├── fontdata.h
 └── CMakeLists.txt or .pro (depending on your Qt setup)
```

---

## ✅ How to Build

1. Install *Qt 5 or Qt 6*

2. Open project in *Qt Creator*

3. Configure and build

4. Run and enjoy your LED banner 🎉

---

## 📌 Possible Improvements

✔ Add custom fonts

✔ Import text from file

✔ Export animations as GIF/video

✔ Add vertical scrolling mode

✔ Support special characters

---

## 👤 Author

Here you can find more of my projects:

👉 [https://github.com/themissellier/My-projects](https://github.com/themissellier/My-projects)

---
