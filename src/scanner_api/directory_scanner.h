#pragma once

#include <filesystem>
#include <queue>
#include <mutex>
#include <atomic>
#include <unordered_map>
#include "logger.h"
#include "scan_report.h"

struct FileDataReport
{
    uint64_t total_files_scanned = 0;
    uint64_t malicious_files = 0;
    uint64_t file_analysis_errors = 0;
};

class DirectoryScanner
{

public:
    explicit DirectoryScanner(std::filesystem::path log_path,
                              std::filesystem::path directory_path,
                              std::unordered_map<std::string, std::string> hash_map)
        : _logger(std::move(log_path)),
          _directory_path(std::move(directory_path)),
          _hash_map(std::move(hash_map))
    {
    }
    
    DirectoryScanner(const DirectoryScanner &) = delete;
    DirectoryScanner &operator=(const DirectoryScanner &) = delete;

    FileDataReport ScanDirectory();

private:
    std::queue<std::filesystem::path> _dir_queue;
    std::mutex _queue_mutex;

    std::atomic<uint64_t> _total_files_scanned{0};
    std::atomic<uint64_t> _malicious_files{0};
    std::atomic<uint64_t> _file_analysis_errors{0};

    Logger _logger;

    std::filesystem::path _directory_path;
    const std::unordered_map<std::string, std::string> _hash_map;

    void WorkerThread();
    void ProcessFile(const std::filesystem::path &file);
};
