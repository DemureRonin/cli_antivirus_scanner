#include <gtest/gtest.h>
#include "../../src/args_parser.h"

TEST(ArgsParserTest, ValidArgsAll) {
    char* argv[] = { (char*)"program", (char*)"--base", (char*)"10",
                     (char*)"--log", (char*)"log.txt", (char*)"--path", (char*)"file.txt" };
    int argc = 7;
    auto res = ArgsParser::Parse(argc, argv);
    ASSERT_TRUE(res.has_value());
    EXPECT_EQ(res->at("--base"), "10");
    EXPECT_EQ(res->at("--log"), "log.txt");
    EXPECT_EQ(res->at("--path"), "file.txt");
}

TEST(ArgsParserTest, ValidArgsAll_Shuffled1) {
    char* argv[] = { (char*)"program", (char*)"--log", (char*)"log.txt",
                     (char*)"--path", (char*)"file.txt", (char*)"--base", (char*)"10" };
    int argc = 7;
    auto res = ArgsParser::Parse(argc, argv);
    ASSERT_TRUE(res.has_value());
    EXPECT_EQ(res->at("--base"), "10");
    EXPECT_EQ(res->at("--log"), "log.txt");
    EXPECT_EQ(res->at("--path"), "file.txt");
}

TEST(ArgsParserTest, ValidArgsAll_Shuffled2) {
    char* argv[] = { (char*)"program", (char*)"--path", (char*)"file.txt",
                     (char*)"--base", (char*)"10", (char*)"--log", (char*)"log.txt" };
    int argc = 7;
    auto res = ArgsParser::Parse(argc, argv);
    ASSERT_TRUE(res.has_value());
    EXPECT_EQ(res->at("--base"), "10");
    EXPECT_EQ(res->at("--log"), "log.txt");
    EXPECT_EQ(res->at("--path"), "file.txt");
}

TEST(ArgsParserTest, TooFewArgs) {
    char* argv[] = { (char*)"program", (char*)"--base", (char*)"10" };
    int argc = 3;
    auto res = ArgsParser::Parse(argc, argv);
    ASSERT_FALSE(res.has_value());
}

TEST(ArgsParserTest, DuplicateKey) {
    char* argv[] = { (char*)"program", (char*)"--base", (char*)"10",
                     (char*)"--base", (char*)"20", (char*)"--log", (char*)"log.txt" };
    int argc = 7;
    auto res = ArgsParser::Parse(argc, argv);
    ASSERT_FALSE(res.has_value());
}

TEST(ArgsParserTest, InvalidKey) {
    char* argv[] = { (char*)"program", (char*)"--base", (char*)"10",
                     (char*)"--wrong", (char*)"val", (char*)"--log", (char*)"log.txt" };
    int argc = 7;
    auto res = ArgsParser::Parse(argc, argv);
    ASSERT_FALSE(res.has_value());
}

TEST(ArgsParserTest, MissingValue) {
    char* argv[] = { (char*)"program", (char*)"--base", (char*)"10",
                     (char*)"--log" , (char*)"--path", (char*)"file.txt" };
    int argc = 7;
    auto res = ArgsParser::Parse(argc, argv);
    ASSERT_FALSE(res.has_value());
}

TEST(ArgsParserTest, ValueStartsWithDash) {
    char* argv[] = { (char*)"program", (char*)"--base", (char*)"-10",
                     (char*)"--log", (char*)"-log.txt", (char*)"--path", (char*)"-file.txt" };
    int argc = 7;
    auto res = ArgsParser::Parse(argc, argv);
    ASSERT_TRUE(res.has_value());
    EXPECT_EQ(res->at("--base"), "-10");
    EXPECT_EQ(res->at("--log"), "-log.txt");
    EXPECT_EQ(res->at("--path"), "-file.txt");
}

TEST(ArgsParserTest, MixedValidAndInvalid) {
    char* argv[] = { (char*)"program", (char*)"--base", (char*)"10",
                     (char*)"--log", (char*)"log.txt", (char*)"--wrong", (char*)"file.txt" };
    int argc = 7;
    auto res = ArgsParser::Parse(argc, argv);
    ASSERT_FALSE(res.has_value());
}

TEST(ArgsParserTest, KeysShuffledButValid) {
    char* argv[] = { (char*)"program", (char*)"--log", (char*)"log.txt",
                     (char*)"--base", (char*)"10", (char*)"--path", (char*)"file.txt" };
    int argc = 7;
    auto res = ArgsParser::Parse(argc, argv);
    ASSERT_TRUE(res.has_value());
    EXPECT_EQ(res->at("--base"), "10");
    EXPECT_EQ(res->at("--log"), "log.txt");
    EXPECT_EQ(res->at("--path"), "file.txt");
}

TEST(ArgsParserTest, KeysShuffled2ButValid) {
    char* argv[] = { (char*)"program", (char*)"--path", (char*)"file.txt",
                     (char*)"--log", (char*)"log.txt", (char*)"--base", (char*)"10" };
    int argc = 7;
    auto res = ArgsParser::Parse(argc, argv);
    ASSERT_TRUE(res.has_value());
    EXPECT_EQ(res->at("--base"), "10");
    EXPECT_EQ(res->at("--log"), "log.txt");
    EXPECT_EQ(res->at("--path"), "file.txt");
}
