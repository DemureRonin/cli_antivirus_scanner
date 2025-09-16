#pragma once

#include <optional>
#include <unordered_map>
#include <string>
#include <array>

class ArgsParser
{
public:
    static std::optional<std::unordered_map<std::string, std::string>>
    Parse(int argc, char *argv[])
    {

        static const int necessary_args = 7;
        if (argc < necessary_args)
        {
            return std::nullopt;
        }

        std::unordered_map<std::string, std::string> args_map;
        size_t i = 1;

        while (i < argc)
        {
            std::string arg = argv[i];

            if (!IsValid(arg))
            {
                return std::nullopt;
            }
            if (args_map.find(arg) != args_map.end())
            {
                return std::nullopt;
            }
            if (i + 1 >= argc)
            {
                return std::nullopt;
            }

            args_map[arg] = argv[i + 1];
            i += 2;
        }
        return args_map;
    }

private:
    static bool IsValid(const std::string &arg)
    {
        static const std::array<std::string, 3> valid_args = {"--base", "--log", "--path"};
        return std::find(valid_args.begin(), valid_args.end(), arg) != valid_args.end();
    }
};
