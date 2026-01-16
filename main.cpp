#include <QApplication>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Global Pomodoro professional style
    app.setStyleSheet(R"(
        QMainWindow {
            background-color: #1e1e1e;
        }

        QLabel#TimeLabel {
            color: #ffffff;
            font-size: 64px;
            font-weight: bold;
        }

        QLabel#StatusLabel {
            color: #aaaaaa;
            font-size: 16px;
        }

        QLabel#QuoteLabel {
            color: #888888;
            font-size: 13px;
            font-style: italic;
        }

        QPushButton {
            background-color: #2d2d2d;
            color: white;
            border-radius: 8px;
            padding: 10px 18px;
            font-size: 14px;
        }

        QPushButton:hover {
            background-color: #3a3a3a;
        }

        QPushButton#MainButton {
            background-color: #e63946;
            font-size: 18px;
            font-weight: bold;
            border-radius: 20px;
            padding: 12px;
        }

        QPushButton#MainButton:hover {
            background-color: #ef4b59;
        }
    )");

    MainWindow w;
    w.resize(380, 460);
    w.show();

    return app.exec();
}
