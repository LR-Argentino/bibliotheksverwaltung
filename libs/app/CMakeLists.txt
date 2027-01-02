# Mindestens 6.12.1: Ältere Versionen haben bekannte Sicherheitslücken (u. a. CVE-2026-141946).
find_package(Qt6 6.12.1 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

qt_add_executable(bibliotheksverwaltung
        src/bib/app/main.cpp
        src/bib/app/StringConversion.cpp
        src/bib/app/BookTableModel.cpp
        src/bib/app/MemberTableModel.cpp
        src/bib/app/TransactionTableModel.cpp
        src/bib/app/SortableTable.cpp
        src/bib/app/MainWindow.cpp
        src/bib/app/FormDialog.cpp
        src/bib/app/BookDialog.cpp
        src/bib/app/MemberDialog.cpp
        src/bib/app/MessageDialogs.cpp
        src/bib/app/DetailsPanel.cpp
        src/bib/app/DateText.cpp
        src/bib/app/Heading.cpp
        src/bib/app/Theme.cpp
        src/bib/app/Badge.cpp
        src/bib/app/BadgeDelegate.cpp
        src/bib/app/Icons.cpp
        src/bib/app/RecordView.cpp
        src/bib/app/BookView.cpp
        src/bib/app/MemberView.cpp
        src/bib/app/FieldMarking.cpp
        src/bib/app/RecordText.cpp
        src/bib/app/IdField.cpp
        src/bib/app/PreviewBox.cpp
        src/bib/app/TransactionTable.cpp
        src/bib/app/LoanView.cpp
        src/bib/app/ReportView.cpp
        src/bib/app/Startup.cpp
)

# Pfeile für Auswahllisten und Zahlenfelder, im Programm unter ":/arrow-down.png" usw.
qt_add_resources(bibliotheksverwaltung "arrows"
        PREFIX "/"
        BASE data
        FILES
        data/arrow-down.png
        data/arrow-down@2x.png
        data/arrow-up.png
        data/arrow-up@2x.png
)

target_include_directories(bibliotheksverwaltung
        PRIVATE
        src
)

target_link_libraries(bibliotheksverwaltung
        PRIVATE
        bib_core
        Qt6::Widgets
)

set_target_properties(bibliotheksverwaltung PROPERTIES
        MACOSX_BUNDLE ON
        WIN32_EXECUTABLE ON
)