# Simple CLI Antivirus App

## Description
A command-line utility that recursively scans a directory for malicious files by checking MD5 hashes against a CSV database and logs results. Outputs total files scanned, malicious files, errors, and execution time.

## Build CLI

```bash
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release 
```

## Build Tests

```bash
mkdir tests/googletests/build
cd tests/googletests/build
cmake .. -DCMAKE_BUILD_TYPE=Debug
cmake --build . --config Debug
ctest -C Debug
```

