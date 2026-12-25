#include <QApplication>
#include <QMainWindow>
#include <QString>

#include "bib/Version.hpp"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    QMainWindow window;
    const auto version = bib::version();
    window.setWindowTitle(QString("Bibliotheksverwaltung %1")
        .arg(QString::fromUtf8(version.data(), static_cast<qsizetype>(version.size()))));
    window.resize(1000, 700);
    window.show();

    return app.exec();
}
