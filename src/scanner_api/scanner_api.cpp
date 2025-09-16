#define SCANNER_EXPORTS
#include "scanner_api.h"
#include "csv_parser.h"
#include "directory_scanner.h"
#include <iostream>
#include <filesystem>

ScanReport RunUtil(const char *csv_path, const char *log_path, const char *directory_path)
{
    auto time_start = std::chrono::steady_clock::now();

    ScanReport report{};

    std::filesystem::path csv_path_obj(csv_path);
    if (!std::filesystem::exists(csv_path_obj))
    {
        report.error_code = ScanError::CsvNotFound;
        return report;
    }

    std::filesystem::path directory_path_obj(directory_path);
    if (!std::filesystem::exists(csv_path_obj))
    {
        report.error_code = ScanError::DirectoryNotFound;
        return report;
    }
    
    std::filesystem::path log_path_obj(log_path);

    auto res = CVSParser::ParseCSV(csv_path);

    if (!res.has_value())
    {
        report.error_code = ScanError::CsvReadError;
        return report;
    }
    auto hash_map = res.value();

    DirectoryScanner scanner(log_path_obj, directory_path_obj, hash_map);
    auto [total, malicious, errors] = scanner.ScanDirectory();

    report.total_files_scanned = total;
    report.malicious_files = malicious;
    report.file_analisys_errors = errors;

    auto end = std::chrono::steady_clock::now();

    report.time_taken = std::chrono::duration_cast<std::chrono::milliseconds>(end - time_start).count();
    return report;
}
