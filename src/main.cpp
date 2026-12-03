#include <QApplication>
#include "MainWindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setStyle("Fusion");

    // Surgical Dark Slate Theme
    const QString darkStyleSheet = R"(
        QMainWindow, QWidget {
            background-color: #16181D;
            color: #E2E8F0;
            font-family: -apple-system, BlinkMacSystemFont, "SF Pro Text", "Helvetica Neue", sans-serif;
            font-size: 13px;
        }
        QGroupBox {
            background-color: #1E2128;
            border: 1px solid #2D323E;
            border-radius: 8px;
            margin-top: 14px;
            padding: 12px 10px 10px 10px;
            font-weight: 600;
            color: #94A3B8;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 10px;
            padding: 0 6px;
            color: #CBD5E1;
        }
        QPushButton {
            background-color: #282C37;
            border: 1px solid #383E4E;
            border-radius: 6px;
            padding: 7px 10px;
            color: #E2E8F0;
            font-weight: 500;
        }
        QPushButton:hover {
            background-color: #323746;
            border-color: #4B5368;
        }
        QPushButton:pressed {
            background-color: #1F232C;
        }
        QPushButton:checked {
            background-color: #0D3B36;
            border: 1.5px solid #00D4AA;
            color: #00F5C4;
            font-weight: 600;
        }
        QPushButton#primaryBtn {
            background-color: #0F766E;
            border: 1px solid #14B8A6;
            color: #FFFFFF;
            font-weight: 600;
        }
        QPushButton#primaryBtn:hover {
            background-color: #115E59;
        }
        QPushButton:disabled {
            background-color: #1B1E24;
            border-color: #252932;
            color: #525B6E;
        }
        QSlider::groove:horizontal {
            height: 6px;
            background: #2B303C;
            border-radius: 3px;
        }
        QSlider::handle:horizontal {
            background: #00D4AA;
            border: 2px solid #16181D;
            width: 16px;
            height: 16px;
            margin: -5px 0;
            border-radius: 8px;
        }
        QSlider::sub-page:horizontal {
            background: #0D9488;
            border-radius: 3px;
        }
        QLabel#metaLabel {
            color: #94A3B8;
            font-size: 11.5px;
            line-height: 1.35;
        }
        QLabel#hintLabel {
            background-color: #1A1D24;
            border: 1px solid #262B36;
            border-radius: 6px;
            padding: 8px;
            color: #64748B;
            font-size: 11px;
        }
        QGraphicsView {
            border: 1px solid #2D323E;
            border-radius: 8px;
        }
    )";
    app.setStyleSheet(darkStyleSheet);

    MainWindow window;
    window.show();

    return app.exec();
}
