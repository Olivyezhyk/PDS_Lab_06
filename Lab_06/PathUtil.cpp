#include "PathUtil.h"
#include "GraphAddInstr.h"

#include <fstream>
#include <iostream>
#include <filesystem>
#include <thread>
#include <chrono>

bool FileValidator::existDir(std::wstring dir) {
    return std::filesystem::exists(dir) && std::filesystem::is_directory(dir);
}

bool FileValidator::isValidFileName(std::wstring name, std::wstring dir) {
    const std::wstring invalidChars = L"<>:\"/\\|?*";
    const std::filesystem::path filePath = std::filesystem::path(dir) / (name + L".txt");

    if (std::filesystem::exists(filePath)) {
        std::wcout << L"A file with this name already exists.\n";
        return false;
    }

    return name.find_first_of(invalidChars) == std::wstring::npos;
}
