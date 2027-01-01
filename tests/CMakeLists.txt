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

  add_executable(e2e_tests
    e2e/EmptyWindowTest.cpp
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
          Qt6::Test
          Qt6::Widgets
  )

  include(GoogleTest)

  # TODO: Teststufen: unit, integration, e2e. Spätere integration_tests bekommen das Label "integration".
  gtest_discover_tests(core_tests
          PROPERTIES
          LABELS "unit"
  )

  add_test(NAME EmptyWindowTest COMMAND e2e_tests)

  set_tests_properties(EmptyWindowTest PROPERTIES
          LABELS "e2e"
          ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
  )