#include <QApplication>
#include <QMainWindow>
#include <QString>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle(QString("Bibliotheksverwaltung"));
    window.resize(1000, 700);
    window.show();

    return app.exec();
}
