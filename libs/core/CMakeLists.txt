include(FetchContent)
FetchContent_Declare(
        utf8proc
        URL https://github.com/JuliaStrings/utf8proc/archive/refs/tags/v2.12.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(utf8proc)

add_library(bib_core
        STATIC
        src/bib/Book.cpp
        src/bib/DailyReport.cpp
        src/bib/Member.cpp
        include/bib/Book.hpp
        include/bib/BookInput.hpp
        include/bib/BookStatus.hpp
        include/bib/DailyReport.hpp
        include/bib/ErrorCode.hpp
        include/bib/FieldError.hpp
        include/bib/Member.hpp
        include/bib/MemberInput.hpp
        include/bib/Result.hpp
        include/bib/Transaction.hpp
        include/bib/TransactionType.hpp
        include/bib/SearchForm.hpp
        src/bib/SearchForm.cpp
        include/bib/Id.hpp
        include/bib/IdFormat.hpp
        src/bib/IdFormat.cpp
        include/bib/InputCleaning.hpp
        src/bib/InputCleaning.cpp
        include/bib/Messages.hpp
        src/bib/Messages.cpp
        include/bib/Clock.hpp
        include/bib/Validator.hpp
        src/bib/Validator.cpp
        include/bib/BinaryWriter.hpp
        src/bib/BinaryWriter.cpp
        include/bib/BinaryReader.hpp
        src/bib/BinaryReader.cpp
        include/bib/Crc32.hpp
        src/bib/Crc32.cpp
        include/bib/StoredList.hpp
        include/bib/LibraryData.hpp
        include/bib/IStorage.hpp
)

target_include_directories(bib_core
        PUBLIC
        include
        PRIVATE
        src
)

target_link_libraries(bib_core
        PRIVATE
        utf8proc::utf8proc
)
