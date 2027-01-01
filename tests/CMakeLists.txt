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

  # Eine App lässt sich nicht einbinden wie eine Bibliothek. Deshalb werden ihre Quellen
  # (ohne main.cpp) hier ein zweites Mal übersetzt (OE-4.11 in add-desktop-ui).
  set(app_source_dir ${PROJECT_SOURCE_DIR}/libs/app/src)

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

  target_link_libraries(e2e_tests
          PRIVATE
          bib_core
          Qt6::Test
          Qt6::Widgets
  )

  include(GoogleTest)

  # TODO: Teststufen: unit, integration, e2e. Spätere integration_tests bekommen das Label "integration".
  gtest_discover_tests(core_tests
          PROPERTIES
          LABELS "unit"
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
  )

  foreach(test_class IN LISTS e2e_test_classes)
      add_test(NAME ${test_class} COMMAND e2e_tests ${test_class})
  endforeach()

  set_tests_properties(${e2e_test_classes} PROPERTIES
          LABELS "e2e"
          ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
  )
