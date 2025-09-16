#include "directory_scanner.h"
#include "scan_report.h"

#include <unordered_map>
#include <thread>

#include "quick_digest/quickdigest5.hpp"

FileDataReport DirectoryScanner::ScanDirectory()
{
    _dir_queue.push(_directory_path);

    size_t num_threads = std::thread::hardware_concurrency();
    std::vector<std::thread> threads;
    for (size_t i = 0; i < num_threads; ++i)
        threads.emplace_back(&DirectoryScanner::WorkerThread, this);

    for (auto &t : threads)
        t.join();

    return {_total_files_scanned.load(),
            _malicious_files.load(),
            _file_analysis_errors.load()};
}

void DirectoryScanner::WorkerThread()
{
    while (true)
    {
        std::filesystem::path dir;
        {
            std::unique_lock<std::mutex> lock(_queue_mutex);
            if (_dir_queue.empty())
                return;
            dir = _dir_queue.front();
            _dir_queue.pop();
        }

        std::error_code ec;
        for (auto &entry : std::filesystem::directory_iterator(dir, ec))
        {
            if (ec)
            {
                _file_analysis_errors++;
                _logger.LogError("Iterator error: " + ec.message());
                continue;
            }

            if (entry.is_directory(ec))
            {
                std::unique_lock<std::mutex> lock(_queue_mutex);
                _dir_queue.push(entry.path());
            }
            else if (entry.is_regular_file(ec))
            {
                ProcessFile(entry.path());
            }
        }
    }
}

void DirectoryScanner::ProcessFile(const std::filesystem::path &file)
{
    try
    {
        std::string md5_hash = QuickDigest5::fileToHash(file.string());
        auto it = _hash_map.find(md5_hash);
        bool malicious = it != _hash_map.end();
        std::string verdict = malicious ? it->second : "Clean";

        _total_files_scanned++;
        if (malicious)
            _malicious_files++;

        _logger.LogResult(file, md5_hash, verdict);
    }
    catch (...)
    {
        _file_analysis_errors++;
    }
}
