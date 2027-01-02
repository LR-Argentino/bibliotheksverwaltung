#include "bib/app/MainWindow.hpp"

#include <QDateTime>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QStackedWidget>
#include <QStatusBar>

#include "bib/LibraryService.hpp"
#include "bib/app/BookView.hpp"
#include "bib/app/Colors.hpp"
#include "bib/app/Icons.hpp"
#include "bib/app/LoanView.hpp"
#include "bib/app/MemberView.hpp"
#include "bib/app/ReportView.hpp"

namespace bib::app {
    namespace {
        constexpr int initialWidth = 1280;
        constexpr int initialHeight = 800;
        constexpr int navigationWidth = 228;
        constexpr int navigationIconSize = 18;
    }

    MainWindow::MainWindow(LibraryService& service, const Clock& clock, QWidget* parent)
        : QMainWindow(parent),
          navigation_(new QListWidget(this)),
          views_(new QStackedWidget(this)),
          lastSaved_(new QLabel(this)) {
        resize(initialWidth, initialHeight);

        navigation_->setObjectName("navigation");
        navigation_->setFixedWidth(navigationWidth);
        navigation_->setIconSize({navigationIconSize, navigationIconSize});
        views_->setObjectName("views");
        lastSaved_->setObjectName("lastSaved");

        auto* loans = new LoanView(service, clock, this);
        auto* books = new BookView(service, clock, this);
        auto* members = new MemberView(service, this);
        addView("Ausleihe & Rückgabe", Icon::Loans, loans);
        addView("Bücher", Icon::Books, books);
        addView("Ausleihende", Icon::Members, members);
        addView("Tagesbericht", Icon::Report, new ReportView(service, clock, this));

        auto* content = new QWidget(this);
        auto* layout = new QHBoxLayout(content);
        // Navigationsleiste und Ansicht reichen bis an den Rand des Fensters.
        layout->setContentsMargins({});
        layout->setSpacing(0);
        layout->addWidget(navigation_);
        layout->addWidget(views_);
        setCentralWidget(content);
        statusBar()->setSizeGripEnabled(false);
        statusBar()->addWidget(lastSaved_);

        connect(navigation_, &QListWidget::currentRowChanged, views_, &QStackedWidget::setCurrentIndex);
        connect(navigation_, &QListWidget::currentItemChanged, this,
                [this](QListWidgetItem* current, QListWidgetItem* previous) {
                    setWindowTitle("Bibliotheksverwaltung – " + current->text());
                    QFont font = navigation_->font();
                    if (previous != nullptr) {
                        previous->setFont(font);
                    }
                    font.setWeight(QFont::DemiBold);
                    current->setFont(font);
                });
        showView(View::Loans);

        // Ohne Wert gab es einen unerwarteten Fehler. Dann ist auch kein Zeitpunkt bekannt.
        const auto showLastSaved = [this, &service] {
            updateStatusBar(service.lastSaved().value().value_or(std::nullopt));
        };
        showLastSaved();
        connect(loans, &LoanView::dataChanged, this, showLastSaved);
        connect(books, &RecordView::dataChanged, this, showLastSaved);
        connect(members, &RecordView::dataChanged, this, showLastSaved);

        // Die Detailspalten zeigen auch Daten der anderen Ansicht: Name der Person, Titel der Bücher.
        connect(books, &RecordView::dataChanged, members, &RecordView::refresh);
        connect(members, &RecordView::dataChanged, books, &RecordView::refresh);

        // Eine Buchung ändert den Status des Buchs und die Bücher der Person. Umgekehrt ist nichts nötig:
        // LoanView und ReportView lesen den Bestand bei jedem Anzeigen neu.
        connect(loans, &LoanView::dataChanged, books, &RecordView::refresh);
        connect(loans, &LoanView::dataChanged, members, &RecordView::refresh);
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

    void MainWindow::addView(const QString& title, Icon icon, QWidget* view) {
        const QIcon image = createIcon(icon, colors::navigationText, colors::navigationSelectedText);
        navigation_->addItem(new QListWidgetItem(image, title));
        views_->addWidget(view);
    }
}
