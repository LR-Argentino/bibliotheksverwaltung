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
        src/bib/app/Startup.cpp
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