#include <gtest/gtest.h>
#include <filesystem>
#include <fstream>
#include "../../src/scanner_api/directory_scanner.h"
#include "../../src/scanner_api/quick_digest/quickdigest5.hpp"

namespace fs = std::filesystem;

TEST(DirectoryScannerTest, EmptyDirectory)
{
    fs::path temp_dir = fs::temp_directory_path() / "empty_dir_test";
    fs::create_directory(temp_dir);

    std::unordered_map<std::string, std::string> hash_map;
    DirectoryScanner scanner("log.txt", temp_dir, hash_map);

    auto report = scanner.ScanDirectory();

    EXPECT_EQ(report.total_files_scanned, 0);
    EXPECT_EQ(report.malicious_files, 0);
    EXPECT_EQ(report.file_analysis_errors, 0);

    fs::remove(temp_dir);
}

TEST(DirectoryScannerTest, MultipleFilesClean)
{
    fs::path temp_dir = fs::temp_directory_path() / "files_test";
    fs::create_directory(temp_dir);

    fs::path file1 = temp_dir / "file1.txt";
    fs::path file2 = temp_dir / "file2.txt";
    std::ofstream(file1) << "Hello";
    std::ofstream(file2) << "World";

    std::unordered_map<std::string, std::string> hash_map;
    DirectoryScanner scanner("log.txt", temp_dir, hash_map);

    auto report = scanner.ScanDirectory();

    EXPECT_EQ(report.total_files_scanned, 2);
    EXPECT_EQ(report.malicious_files, 0);
    EXPECT_EQ(report.file_analysis_errors, 0);

    fs::remove(file1);
    fs::remove(file2);
    fs::remove(temp_dir);
}

TEST(DirectoryScannerTest, MaliciousFileDetected)
{
    fs::path temp_dir = fs::temp_directory_path() / "malicious_test";
    fs::create_directory(temp_dir);

    fs::path file = temp_dir / "evil.txt";
    std::ofstream(file) << "MaliciousContent";

    std::string hash = QuickDigest5::fileToHash(file.string());
    std::unordered_map<std::string, std::string> hash_map = {{hash, "Malicious"}};

    DirectoryScanner scanner("log.txt", temp_dir, hash_map);
    auto report = scanner.ScanDirectory();

    EXPECT_EQ(report.total_files_scanned, 1);
    EXPECT_EQ(report.malicious_files, 1);
    EXPECT_EQ(report.file_analysis_errors, 0);

    fs::remove(file);
    fs::remove(temp_dir);
}

TEST(DirectoryScannerTest, RecursiveDirectories)
{
    fs::path temp_dir = fs::temp_directory_path() / "recursive_test";
    fs::create_directory(temp_dir);
    fs::path subdir = temp_dir / "sub";
    fs::create_directory(subdir);

    fs::path file_root = temp_dir / "root.txt";
    fs::path file_sub = subdir / "sub.txt";
    std::ofstream(file_root) << "Root";
    std::ofstream(file_sub) << "Sub";

    std::unordered_map<std::string, std::string> hash_map;
    DirectoryScanner scanner("log.txt", temp_dir, hash_map);

    auto report = scanner.ScanDirectory();
    EXPECT_EQ(report.total_files_scanned, 2);

    fs::remove(file_root);
    fs::remove(file_sub);
    fs::remove(subdir);
    fs::remove(temp_dir);
}