#include "bib/app/Theme.hpp"

#include <array>
#include <utility>

#include <QApplication>
#include <QPalette>
#include <QPushButton>
#include <QString>
#include <QStyle>
#include <QStyleHints>
#include <QVBoxLayout>

#include "bib/app/Colors.hpp"

namespace bib::app {
    namespace {
        constexpr int pageMarginSide = 24;
        constexpr int pageMarginTop = 20;
        constexpr int pageSpacing = 16;

        // Platzhalter im Stylesheet und ihre Farbe. Keiner darf der Anfang eines anderen sein.
        constexpr std::array<std::pair<const char*, const char*>, 31> placeholders{{
            {"@window;", colors::window},
            {"@surface;", colors::surface},
            {"@text;", colors::text},
            {"@secondaryText;", colors::secondaryText},
            {"@captionText;", colors::captionText},
            {"@border;", colors::border},
            {"@controlBorder;", colors::controlBorder},
            {"@controlHover;", colors::controlHover},
            {"@mutedSurface;", colors::mutedSurface},
            {"@rowLine;", colors::rowLine},
            {"@selectedRow;", colors::selectedRow},
            {"@navigation;", colors::navigation},
            {"@navigationText;", colors::navigationText},
            {"@navigationHover;", colors::navigationHover},
            {"@navigationSelected;", colors::navigationSelected},
            {"@navigationSelectedText;", colors::navigationSelectedText},
            {"@statusBar;", colors::statusBar},
            {"@statusBarText;", colors::statusBarText},
            {"@statusBarBorder;", colors::statusBarBorder},
            {"@primary;", colors::primary},
            {"@primaryHover;", colors::primaryHover},
            {"@primaryDisabled;", colors::primaryDisabled},
            {"@danger;", colors::danger},
            {"@dangerHover;", colors::dangerHover},
            {"@dangerBorder;", colors::dangerBorder},
            {"@invalidField;", colors::invalidField},
            {"@errorText;", colors::errorText},
            {"@lent;", colors::lent},
            {"@noticeText;", colors::noticeText},
            {"@preview;", colors::preview},
            {"@previewBorder;", colors::previewBorder},
        }};

        // Der Strichpunkt gehört zum Platzhalter und bleibt beim Ersetzen stehen.
        // Klassen mit Namespace schreibt Qt hier mit "--" statt "::".
        constexpr auto styleSheetText = R"(
            /* Navigationsleiste */
            QListWidget#navigation {
                background: @navigation;
                border: none;
                border-right: 1px solid @border;
                padding: 16px 12px;
                outline: 0;
                font-size: 14px;
            }
            QListWidget#navigation::item {
                color: @navigationText;
                height: 40px;
                margin-bottom: 4px;
                padding-left: 12px;
                border-radius: 6px;
            }
            QListWidget#navigation::item:hover { background: @navigationHover; }
            QListWidget#navigation::item:selected {
                background: @navigationSelected;
                color: @navigationSelectedText;
            }

            /* Statusleiste */
            QStatusBar {
                background: @statusBar;
                border-top: 1px solid @statusBarBorder;
                min-height: 27px;
            }
            QStatusBar::item { border: none; }
            QStatusBar QLabel { color: @statusBarText; font-size: 12px; padding-left: 8px; }

            /* Knöpfe */
            QPushButton {
                background: @surface;
                color: @text;
                border: 1px solid @controlBorder;
                border-radius: 6px;
                min-height: 34px;
                padding: 0 14px;
                font-weight: 500;
            }
            QPushButton:hover { background: @controlHover; }
            QPushButton:focus { border: 2px solid @primary; padding: 0 13px; min-height: 32px; }
            QPushButton:disabled { background: @mutedSurface; color: @captionText; border-color: @border; }
            QPushButton[buttonStyle="primary"] {
                background: @primary;
                color: @surface;
                border-color: @primary;
            }
            QPushButton[buttonStyle="primary"]:hover { background: @primaryHover; }
            QPushButton[buttonStyle="primary"]:focus { border-color: @navigationSelectedText; }
            QPushButton[buttonStyle="primary"]:disabled {
                background: @primaryDisabled;
                color: @secondaryText;
                border-color: @primaryDisabled;
            }
            QPushButton[buttonStyle="danger"]:enabled { color: @danger; border-color: @dangerBorder; }
            QPushButton[buttonStyle="dangerConfirm"] {
                background: @danger;
                color: @surface;
                border-color: @danger;
            }
            QPushButton[buttonStyle="dangerConfirm"]:hover { background: @dangerHover; }
            QPushButton[buttonStyle="dangerConfirm"]:focus { border-color: @text; }

            /* Eingabefelder */
            QLineEdit, QComboBox, QAbstractSpinBox {
                background: @surface;
                color: @text;
                border: 1px solid @controlBorder;
                border-radius: 6px;
                min-height: 34px;
                padding: 0 10px;
                font-size: 14px;
            }
            QLineEdit:focus, QComboBox:focus, QAbstractSpinBox:focus {
                border: 2px solid @primary;
                padding: 0 9px;
                min-height: 32px;
            }
            QLineEdit:read-only { background: @mutedSurface; color: @secondaryText; }
            QLineEdit[invalid="true"], QAbstractSpinBox[invalid="true"] {
                background: @invalidField;
                border-color: @danger;
            }
            QComboBox::drop-down, QDateEdit::drop-down { border: none; width: 28px; }
            QSpinBox::up-button, QSpinBox::down-button { border: none; width: 20px; }
            QComboBox::down-arrow, QDateEdit::down-arrow {
                image: url(:/arrow-down.png);
                width: 16px;
                height: 16px;
            }
            QSpinBox::up-arrow { image: url(:/arrow-up.png); width: 16px; height: 16px; }
            QSpinBox::down-arrow { image: url(:/arrow-down.png); width: 16px; height: 16px; }
            /* Das Textfeld im Inneren eines Zahlen- oder Datumsfelds hat keinen eigenen Rahmen. */
            QAbstractSpinBox QLineEdit, QAbstractSpinBox QLineEdit:focus {
                background: transparent;
                border: none;
                min-height: 0;
                padding: 0;
            }
            QLabel[errorText="true"] { color: @errorText; font-size: 12px; }

            /* Tabellen */
            bib--app--SortableTable {
                background: @surface;
                border: 1px solid @border;
                border-radius: 8px;
                outline: 0;
                selection-background-color: @selectedRow;
                selection-color: @text;
            }
            bib--app--SortableTable::item { border-bottom: 1px solid @rowLine; padding: 0 9px; }
            bib--app--SortableTable::item:selected { background: @selectedRow; }
            bib--app--SortableTable QHeaderView { background: transparent; border: none; }
            bib--app--SortableTable QHeaderView::section {
                background: @mutedSurface;
                color: @secondaryText;
                border: none;
                border-bottom: 1px solid @border;
                padding: 10px 12px;
                font-size: 12px;
                font-weight: 600;
            }
            bib--app--SortableTable QHeaderView::section:first { border-top-left-radius: 7px; }
            bib--app--SortableTable QHeaderView::section:last { border-top-right-radius: 7px; }

            /* Karten */
            QGroupBox, QFrame[card="true"] {
                background: @surface;
                border: 1px solid @border;
                border-radius: 8px;
            }
            QGroupBox { padding-top: 44px; font-size: 15px; font-weight: 600; }
            QGroupBox::title {
                subcontrol-origin: border;
                subcontrol-position: top left;
                left: 14px;
                top: 14px;
                color: @text;
            }
            QGroupBox bib--app--SortableTable {
                border: none;
                border-top: 1px solid @border;
                border-top-left-radius: 0;
                border-top-right-radius: 0;
            }
            QGroupBox QHeaderView::section:first, QGroupBox QHeaderView::section:last { border-radius: 0; }
            QScrollArea#details, QWidget#detailsContent { background: transparent; border: none; }

            /* Kontrollanzeige */
            bib--app--PreviewBox {
                background: @preview;
                border: 1px solid @previewBorder;
                border-radius: 6px;
            }
            bib--app--PreviewBox[lent="true"] { background: @lent; border-color: @lent; }
            bib--app--PreviewBox[lent="true"] QLabel#text { color: @noticeText; }
            QLabel[notice="true"] {
                background: @lent;
                color: @noticeText;
                border-radius: 6px;
                padding: 12px;
            }

            /* Kleinere und ruhigere Schrift */
            QLabel[textStyle="secondary"] { color: @secondaryText; font-size: 13px; }
            QLabel[textStyle="caption"] { color: @captionText; font-size: 12px; }

            /* Dialoge: "Abbrechen" steht auf jedem System links vom Hauptknopf. */
            QDialog { background: @surface; }
            QDialogButtonBox, QMessageBox { button-layout: 3; }
            QFrame#footer { background: @navigation; border: none; border-top: 1px solid @border; }
            QMessageBox[question="true"] QLabel#qt_msgbox_label { font-size: 15px; font-weight: 600; }
            QLabel#qt_msgbox_informativelabel { min-width: 320px; }
        )";

        QString styleSheet() {
            QString text = QString::fromUtf8(styleSheetText);
            for (const auto& [placeholder, color] : placeholders) {
                text.replace(QLatin1StringView(placeholder), QLatin1StringView(color) + ';');
            }
            return text;
        }

        // Für alles, was das Stylesheet nicht nennt, z. B. den Kalender und markierten Text.
        QPalette palette() {
            QPalette palette;
            palette.setColor(QPalette::Window, colors::window);
            palette.setColor(QPalette::WindowText, colors::text);
            palette.setColor(QPalette::Base, colors::surface);
            palette.setColor(QPalette::AlternateBase, colors::mutedSurface);
            palette.setColor(QPalette::Text, colors::text);
            palette.setColor(QPalette::Button, colors::surface);
            palette.setColor(QPalette::ButtonText, colors::text);
            palette.setColor(QPalette::ToolTipBase, colors::surface);
            palette.setColor(QPalette::ToolTipText, colors::text);
            palette.setColor(QPalette::PlaceholderText, colors::captionText);
            palette.setColor(QPalette::Highlight, colors::primary);
            palette.setColor(QPalette::HighlightedText, colors::surface);
            return palette;
        }

        const char* nameOf(ButtonStyle style) {
            switch (style) {
                case ButtonStyle::Primary: return "primary";
                case ButtonStyle::Danger: return "danger";
                case ButtonStyle::DangerConfirm: return "dangerConfirm";
            }
            return "";
        }
    }

    void applyTheme() {
        // Die Dialoge des Betriebssystems ließen sich nicht gestalten.
        QApplication::setAttribute(Qt::AA_DontUseNativeDialogs);
        QApplication::setStyle("Fusion");
        // Stellt auch die Titelleiste des Fensters auf hell.
        QGuiApplication::styleHints()->setColorScheme(Qt::ColorScheme::Light);
        QApplication::setPalette(palette());
        qApp->setStyleSheet(styleSheet());
    }

    void setButtonStyle(QPushButton& button, ButtonStyle style) {
        button.setProperty("buttonStyle", nameOf(style));
        // Ein Dialog gestaltet seine Knöpfe schon beim Hinzufügen. Danach wertet Qt das Stylesheet nicht neu aus.
        button.style()->unpolish(&button);
        button.style()->polish(&button);
    }

    QVBoxLayout* createPageLayout(QWidget* page) {
        auto* layout = new QVBoxLayout(page);
        layout->setContentsMargins(pageMarginSide, pageMarginTop, pageMarginSide, pageMarginTop);
        layout->setSpacing(pageSpacing);
        return layout;
    }
}
