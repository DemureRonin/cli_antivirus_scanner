#pragma once
#include "scanner_api/scanner_api.h"
#include <string>

class FileScanner
{
public:
    explicit FileScanner(const std::string &csvPath,
                         const std::string &logPath,
                         const std::string &dirPath)
        : _csv_path(csvPath), _log_path(logPath), _dir_path(dirPath) {}

    ScanReport Run()
    {
        return RunUtil(_csv_path.c_str(), _log_path.c_str(), _dir_path.c_str());
    }

private:
    std::string _csv_path;
    std::string _log_path;
    std::string _dir_path;
};
