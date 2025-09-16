#pragma once

#if defined(_WIN32) || defined(_WIN64)
#if defined(SCANNER_EXPORTS)
#define SCANNER_API __declspec(dllexport)
#else
#define SCANNER_API __declspec(dllimport)
#endif
#else
#define SCANNER_API __attribute__((visibility("default")))
#endif

#if defined(__cplusplus)
#define SCANNER_NODISCARD [[nodiscard]]
#else
#define SCANNER_NODISCARD
#endif

#include "scan_report.h"

extern "C"
{
  SCANNER_NODISCARD SCANNER_API
      ScanReport
      RunUtil(const char *csv_path, const char *log_path, const char *directory_path);
}
