#pragma once
#include <filesystem>
#include <string>
#include <mutex>
#include <fstream>
class Logger

{
public:
    explicit Logger(const std::filesystem::path &log_path) : _log_file(log_path, std::ios::app) {}

    void LogResult(const std::filesystem::path &file_path, const std::string &md5_hash, const std::string &verdict)
    {
        std::lock_guard<std::mutex> lock(_mutex);
        _log_file << "File: " << file_path << " | Hash: " << md5_hash << " | Verdict: " << verdict << std::endl;
    }
    void LogError(const std::string &err)
    {
        std::lock_guard<std::mutex> lock(_mutex);
        _log_file << "ERROR: " << err  << std::endl;
    }
    Logger(const Logger &) = delete;
    Logger &operator=(const Logger &) = delete;

private:
    std::ofstream _log_file;
    std::mutex _mutex;
};