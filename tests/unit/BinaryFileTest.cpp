#include <gtest/gtest.h>

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <ios>
#include <iterator>
#include <string>
#include <system_error>
#include <vector>

#include "bib/BinaryReader.hpp"
#include "bib/BinaryWriter.hpp"

namespace {
    using Bytes = std::vector<std::uint8_t>;

    class BinaryFileTest : public testing::Test {
    protected:
        // Läuft auch nach einem fehlgeschlagenen Test, es bleibt keine Datei liegen.
        void TearDown() override {
            std::error_code ignored;
            std::filesystem::remove(path_, ignored);
        }

        const std::filesystem::path path_ =
                std::filesystem::path(testing::TempDir()) / "bib_BinaryFileTest.dat";
    };
}

// Ohne std::ios::binary macht Windows aus dem Byte 0A die zwei Bytes 0D 0A.
TEST_F(BinaryFileTest, KeepsLengthTenAsSingleByte) {
    const std::string text = "0123456789";
    bib::BinaryWriter writer;
    writer.writeString(text);

    {
        std::ofstream out(path_, std::ios::binary);
        for (const std::uint8_t byte : writer.bytes()) {
            out.put(static_cast<char>(byte));
        }
        out.close();
        ASSERT_TRUE(out);
    }

    std::ifstream in(path_, std::ios::binary);
    ASSERT_TRUE(in);
    const Bytes content{std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
    in.close(); // Windows löscht keine geöffnete Datei.

    EXPECT_EQ(content, (Bytes{0x0A, 0x00, 0x00, 0x00, '0', '1', '2', '3', '4', '5', '6', '7', '8', '9'}));
    EXPECT_EQ(bib::BinaryReader(content).readString(), text);
}
