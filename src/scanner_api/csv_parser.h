#pragma once
#include <filesystem>
#include <iostream>
#include <optional>
#include <unordered_map>
#include <fstream>
#include <string>

class CVSParser
{
public:
    static std::optional<std::unordered_map<std::string, std::string>> ParseCSV(const std::filesystem::path &csv_file_path)
    {
        std::ifstream file(csv_file_path);
        if (!file.is_open())
        {
            return std::nullopt;
        }

        std::string line;
        std::unordered_map<std::string, std::string> map;

        while (std::getline(file, line))
        {
            std::string::size_type pos = line.find(';');
            if (pos == std::string::npos)
            {
                return std::nullopt;
            }

            std::string key = line.substr(0, pos);
            if (key.empty())
            {
                return std::nullopt;
            }
            
            std::string value = line.substr(pos + 1);

            map[key] = value;
        }

        return map;
    }
};
