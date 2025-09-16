#include <gtest/gtest.h>
#include "../../src/scanner_api/csv_parser.h"
#include <fstream>
#include <filesystem>

class CVSParserTest : public ::testing::Test {
protected:
    std::filesystem::path temp_file;

    void SetUp() override {
        temp_file = std::filesystem::temp_directory_path() / "test.csv";
    }

    void TearDown() override {
        std::error_code ec;
        std::filesystem::remove(temp_file, ec);
    }

    void WriteToFile(const std::string& content) {
        std::ofstream ofs(temp_file);
        ofs << content;
    }
};

TEST_F(CVSParserTest, ValidCSV) {
    WriteToFile("key1;value1\nkey2;value2\nkey3;value3");
    auto result = CVSParser::ParseCSV(temp_file);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->at("key1"), "value1");
    EXPECT_EQ(result->at("key2"), "value2");
    EXPECT_EQ(result->at("key3"), "value3");
}

TEST_F(CVSParserTest, EmptyFile) {
    WriteToFile("");
    auto result = CVSParser::ParseCSV(temp_file);
    ASSERT_TRUE(result.has_value());
    EXPECT_TRUE(result->empty());
}

TEST_F(CVSParserTest, MissingDelimiter) {
    WriteToFile("key1value1\nkey2;value2");
    auto result = CVSParser::ParseCSV(temp_file);
    ASSERT_FALSE(result.has_value());
}

TEST_F(CVSParserTest, EmptyKey) {
    WriteToFile(";value1\nkey2;value2");
    auto result = CVSParser::ParseCSV(temp_file);
    ASSERT_FALSE(result.has_value());
}

TEST_F(CVSParserTest, EmptyValue) {
    WriteToFile("key1;\nkey2;value2");
    auto result = CVSParser::ParseCSV(temp_file);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->at("key1"), "");
    EXPECT_EQ(result->at("key2"), "value2");
}

TEST_F(CVSParserTest, NonexistentFile) {
    std::filesystem::path nonexist_file = temp_file;
    std::filesystem::remove(nonexist_file);
    auto result = CVSParser::ParseCSV(nonexist_file);
    ASSERT_FALSE(result.has_value());
}
