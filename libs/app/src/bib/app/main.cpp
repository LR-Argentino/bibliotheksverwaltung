#include <QApplication>
#include <QMainWindow>
#include <QString>

namespace {
    constexpr int initialWidth = 1000;
    constexpr int initialHeight = 700;
}

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle(QString("Bibliotheksverwaltung"));
    window.resize(initialWidth, initialHeight);
    window.show();

    return app.exec();
}
