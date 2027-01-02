  include(FetchContent)
  FetchContent_Declare(
          googletest
          URL https://github.com/google/googletest/archive/refs/tags/v1.18.0.zip
          DOWNLOAD_EXTRACT_TIMESTAMP TRUE
  )
  set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(googletest)

  find_package(Qt6
          REQUIRED COMPONENTS
          Test
          Widgets
  )

  add_executable(core_tests
          unit/BookTest.cpp
          unit/MemberTest.cpp
          unit/TransactionTest.cpp
          unit/ErrorCodeTest.cpp
          unit/ResultTest.cpp
          unit/InputTest.cpp
          unit/DailyReportTest.cpp
          unit/SearchFormTest.cpp
          unit/IdFormatTest.cpp
          unit/InputCleaningTest.cpp
          unit/ValidatorTest.cpp
          unit/MessagesTest.cpp
          unit/BinaryWriterTest.cpp
          unit/BinaryReaderTest.cpp
          unit/BinaryFileTest.cpp
          unit/Crc32Test.cpp
          unit/StorageTest.cpp
          unit/FileHeaderTest.cpp
          unit/RecordFormatTest.cpp
          unit/BinaryStorageTest.cpp
          unit/BookRepositoryTest.cpp
          unit/MemberRepositoryTest.cpp
          unit/TransactionRepositoryTest.cpp
          unit/ReportServiceTest.cpp
          unit/LoggerTest.cpp
          unit/LibraryServiceTest.cpp
  )

  add_executable(integration_tests
          integration/SaveAndReloadTest.cpp
          integration/DamagedFilesTest.cpp
          integration/FailedSaveTest.cpp
  )

  # Eine App lässt sich nicht einbinden wie eine Bibliothek. Deshalb werden ihre Quellen
  # (ohne main.cpp) hier ein zweites Mal übersetzt (OE-4.11 in add-desktop-ui).
  set(app_source_dir ${PROJECT_SOURCE_DIR}/libs/app/src)
  set(app_data_dir ${PROJECT_SOURCE_DIR}/libs/app/data)

  add_executable(e2e_tests
          e2e/main.cpp
          e2e/EmptyWindowTest.cpp
          e2e/BookTableModelTest.cpp
          e2e/MemberTableModelTest.cpp
          e2e/TransactionTableModelTest.cpp
          e2e/SortableTableTest.cpp
          e2e/MainWindowTest.cpp
          e2e/StartupTest.cpp
          e2e/BookDialogTest.cpp
          e2e/MemberDialogTest.cpp
          e2e/BookViewTest.cpp
          e2e/MemberViewTest.cpp
          e2e/LoanViewTest.cpp
          e2e/ReportViewTest.cpp
          e2e/ThemeTest.cpp
          e2e/RecordScenarioTest.cpp
          e2e/LoanScenarioTest.cpp
          e2e/SearchReportScenarioTest.cpp
          e2e/PersistenceScenarioTest.cpp
          ${app_source_dir}/bib/app/StringConversion.cpp
          ${app_source_dir}/bib/app/BookTableModel.cpp
          ${app_source_dir}/bib/app/MemberTableModel.cpp
          ${app_source_dir}/bib/app/TransactionTableModel.cpp
          ${app_source_dir}/bib/app/SortableTable.cpp
          ${app_source_dir}/bib/app/MainWindow.cpp
          ${app_source_dir}/bib/app/Startup.cpp
          ${app_source_dir}/bib/app/FormDialog.cpp
          ${app_source_dir}/bib/app/BookDialog.cpp
          ${app_source_dir}/bib/app/MemberDialog.cpp
          ${app_source_dir}/bib/app/MessageDialogs.cpp
          ${app_source_dir}/bib/app/DetailsPanel.cpp
          ${app_source_dir}/bib/app/DateText.cpp
          ${app_source_dir}/bib/app/Heading.cpp
          ${app_source_dir}/bib/app/Theme.cpp
          ${app_source_dir}/bib/app/Badge.cpp
          ${app_source_dir}/bib/app/BadgeDelegate.cpp
          ${app_source_dir}/bib/app/Icons.cpp
          ${app_source_dir}/bib/app/RecordView.cpp
          ${app_source_dir}/bib/app/BookView.cpp
          ${app_source_dir}/bib/app/MemberView.cpp
          ${app_source_dir}/bib/app/FieldMarking.cpp
          ${app_source_dir}/bib/app/RecordText.cpp
          ${app_source_dir}/bib/app/IdField.cpp
          ${app_source_dir}/bib/app/PreviewBox.cpp
          ${app_source_dir}/bib/app/TransactionTable.cpp
          ${app_source_dir}/bib/app/LoanView.cpp
          ${app_source_dir}/bib/app/ReportView.cpp
  )

  # Pfeile für Auswahllisten und Zahlenfelder, im Programm unter ":/arrow-down.png" usw.
  qt_add_resources(e2e_tests "arrows"
          PREFIX "/"
          BASE ${app_data_dir}
          FILES
          ${app_data_dir}/arrow-down.png
          ${app_data_dir}/arrow-down@2x.png
          ${app_data_dir}/arrow-up.png
          ${app_data_dir}/arrow-up@2x.png
  )

  target_include_directories(e2e_tests
          PRIVATE
          ${app_source_dir}
          # MemoryStorage.hpp
          unit
  )

  set_target_properties(e2e_tests
          PROPERTIES
          AUTOMOC ON
  )


  target_link_libraries(core_tests
          PRIVATE
          bib_core
          GTest::gtest_main
  )

  target_include_directories(integration_tests
          PRIVATE
          # TestFiles.hpp und TestTime.hpp
          unit
  )

  target_link_libraries(integration_tests
          PRIVATE
          bib_core
          GTest::gtest_main
  )

  target_link_libraries(e2e_tests
          PRIVATE
          bib_core
          Qt6::Test
          Qt6::Widgets
  )

  include(GoogleTest)

  # Teststufen: unit, integration, e2e. Die CI startet jede Stufe über ihr Label.
  gtest_discover_tests(core_tests
          PROPERTIES
          LABELS "unit"
  )

  gtest_discover_tests(integration_tests
          PROPERTIES
          LABELS "integration"
  )

  # Ein Programm für alle Testklassen: Das Argument wählt die Klasse aus.
  set(e2e_test_classes
          EmptyWindowTest
          BookTableModelTest
          MemberTableModelTest
          TransactionTableModelTest
          SortableTableTest
          MainWindowTest
          StartupTest
          BookDialogTest
          MemberDialogTest
          BookViewTest
          MemberViewTest
          LoanViewTest
          ReportViewTest
          ThemeTest
          RecordScenarioTest
          LoanScenarioTest
          SearchReportScenarioTest
          PersistenceScenarioTest
  )

  foreach(test_class IN LISTS e2e_test_classes)
      add_test(NAME ${test_class} COMMAND e2e_tests ${test_class})
  endforeach()

  set_tests_properties(${e2e_test_classes} PROPERTIES
          LABELS "e2e"
          ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
  )
