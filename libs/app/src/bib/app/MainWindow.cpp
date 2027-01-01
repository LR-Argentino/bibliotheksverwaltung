#include "bib/app/MainWindow.hpp"

#include <QDateTime>
#include <QFont>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QStackedWidget>
#include <QStatusBar>
#include <QVBoxLayout>

#include "bib/LibraryService.hpp"

namespace bib::app {
    namespace {
        constexpr int initialWidth = 1280;
        constexpr int initialHeight = 800;
        constexpr int navigationWidth = 228;
        constexpr int headingPixelSize = 22;

        // TODO: Platzhalter, bis LoanView, BookView, MemberView und ReportView fertig sind (Abschnitte 5 bis 8).
        QWidget* createPlaceholder(const QString& title) {
            auto* page = new QWidget;
            auto* heading = new QLabel(title, page);
            heading->setObjectName("heading");
            QFont font = heading->font();
            font.setPixelSize(headingPixelSize);
            font.setBold(true);
            heading->setFont(font);

            auto* layout = new QVBoxLayout(page);
            layout->addWidget(heading);
            layout->addStretch();
            return page;
        }
    }

    MainWindow::MainWindow(const LibraryService& service, QWidget* parent)
        : QMainWindow(parent),
          navigation_(new QListWidget(this)),
          views_(new QStackedWidget(this)),
          lastSaved_(new QLabel(this)) {
        setWindowTitle("Bibliotheksverwaltung");
        resize(initialWidth, initialHeight);

        navigation_->setObjectName("navigation");
        navigation_->setFixedWidth(navigationWidth);
        views_->setObjectName("views");
        lastSaved_->setObjectName("lastSaved");

        for (const QString title : {"Ausleihe & Rückgabe", "Bücher", "Ausleihende", "Tagesbericht"}) {
            addView(title, createPlaceholder(title));
        }

        auto* content = new QWidget(this);
        auto* layout = new QHBoxLayout(content);
        layout->addWidget(navigation_);
        layout->addWidget(views_);
        setCentralWidget(content);
        statusBar()->addWidget(lastSaved_);

        connect(navigation_, &QListWidget::currentRowChanged, views_, &QStackedWidget::setCurrentIndex);
        showView(View::Loans);

        // Ohne Wert gab es einen unerwarteten Fehler. Dann ist auch kein Zeitpunkt bekannt.
        updateStatusBar(service.lastSaved().value().value_or(std::nullopt));
    }

    void MainWindow::showView(View view) {
        // Die Navigationsleiste meldet den Wechsel an views_, so bleiben beide immer gleich.
        navigation_->setCurrentRow(static_cast<int>(view));
    }

    void MainWindow::updateStatusBar(const std::optional<std::chrono::sys_seconds>& lastSaved) {
        if (!lastSaved) {
            lastSaved_->setText("Noch nicht gespeichert");
            return;
        }
        const QDateTime time = QDateTime::fromSecsSinceEpoch(lastSaved->time_since_epoch().count());
        lastSaved_->setText("Gespeichert: " + time.toString("dd.MM.yyyy, HH:mm"));
    }

    void MainWindow::addView(const QString& title, QWidget* view) {
        navigation_->addItem(title);
        views_->addWidget(view);
    }
}
