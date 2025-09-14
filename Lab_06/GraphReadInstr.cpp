#include "GraphReadInstr.h"
#include "PathUtil.h"
#include <iostream>
#include <locale>
#include <string>

std::wstring inputFileNPath() {
    std::locale::global(std::locale("en_US.UTF-8"));

    std::wstring path;
    while (true) {
        std::wcout << L"Enter the full path including the file name to initialize the graph: ";
        std::getline(std::wcin, path);
        if (!FileValidator::existFile(path)) {
            std::wcout << L"Invalid path, graph file not found or path is incorrect. Please try again.\n";
            continue;
        }
        break;
    }
    return path;
}
