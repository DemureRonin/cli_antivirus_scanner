#pragma once
#include "file_scanner.h"
#include "args_parser.h"
#include <iostream>

class ConsoleApp {
public:
    int Run(int argc, char* argv[]) {
        auto parsed = ArgsParser::Parse(argc, argv);
        if (!parsed) {
            PrintError("invalid or missing arguments");
            return 1;
        }

        auto args = parsed.value();
        FileScanner scanner(args["--base"], args["--log"], args["--path"]);
        ScanReport report = scanner.Run();

        if (report.error_code != ScanError::None) {
            PrintScanError(report.error_code);
            return 1;
        }

        PrintReport(report);
        return 0;
    }

private:
    void PrintError(const std::string& msg) {
        std::cout << "scanner_cli - error: " << msg << std::endl;
    }

    void PrintScanError(ScanError code) {
        switch (code) {
            case ScanError::CsvNotFound:
                PrintError("CSV file not found");
                break;
            case ScanError::LogFileNotFound:
                PrintError("log file path not found");
                break;
            case ScanError::DirectoryNotFound:
                PrintError("directory to scan does not exist");
                break;
                case ScanError::CsvReadError:
                PrintError("failed to read CSV file or invalid format");
                break;
            default:
                PrintError("unknown error");
                break;
        }
    }

    void PrintReport(const ScanReport& report) {
        std::cout << "total files scanned: " << report.total_files_scanned << "\n";
        std::cout << "malicious files: " << report.malicious_files << "\n";
        std::cout << "file analysis errors: " << report.file_analisys_errors << "\n";
        std::cout << "time taken (ms): " << report.time_taken << "\n";
    }
};
