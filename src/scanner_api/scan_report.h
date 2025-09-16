#pragma once
#include <cstdint>

enum class ScanError : unsigned int {
    None = 0,
    CsvNotFound,
    CsvReadError,
    LogFileNotFound,
    DirectoryNotFound,
    FileReadError,
    Unknown
};

struct ScanReport
{
    uint64_t total_files_scanned = 0;
    uint64_t malicious_files = 0;
    uint64_t file_analisys_errors = 0;
    uint64_t time_taken = 0;
    ScanError error_code = ScanError::None;
};
