#include "GraphAddInstr.h"
#include "PathUtil.h"
#include <iostream>
#include <locale>
#include <sstream>
#include <algorithm>


std::wstring inputPath() {
    std::locale::global(std::locale("en_US.UTF-8"));

    std::wstring path;
    while (true) {
        std::wcout << L"Enter the path to the directory: ";
        std::getline(std::wcin, path);
        if (!FileValidator::existDir(path)) {
            std::wcout << L"Directory does not exist. Please try again.\n";
            continue;
        }
        break;
    }
    return path;
}

std::wstring inputName(std::wstring dir) {
    std::locale::global(std::locale("en_US.UTF-8"));

    std::wstring name;
    while (true) {
        std::wcout << L"Enter the file name for the graph (without extension): ";
        std::getline(std::wcin, name);
        if (!FileValidator::isValidFileName(name, dir)) {
            std::wcout << L"Invalid file name. Please try again.\n";
            continue;
        }
        break;
    }
    return name;
}

unsigned int getVerticesCount() {
    std::wstring input;
    unsigned int numVertices;
    while (true) {
        std::wcout << L"Enter the number of graph vertices (minimum 1): ";
        std::getline(std::wcin, input);
        std::wstringstream ss(input);
        long tempVertices;
        if (!(ss >> tempVertices) || tempVertices < 1 || tempVertices > std::numeric_limits<unsigned int>::max()) {
            std::wcout << L"Invalid number of vertices. Please try again.\n";
            continue;
        }
        numVertices = static_cast<unsigned int>(tempVertices);
        break;
    }
    return numVertices;
}

unsigned int getEdgesCount(unsigned int verticesCount) {
    std::wstring input;
    unsigned int numEdges;
    uint64_t maxEdges = verticesCount * verticesCount;
    while (true) {
        std::wcout << L"Enter the number of graph edges (minimum 1, maximum " << maxEdges << L"): ";
        std::getline(std::wcin, input);

        std::wstringstream ss(input);
        long tempEdges;
        if (!(ss >> tempEdges) || tempEdges < 1 || tempEdges > maxEdges) {
            std::wcout << L"Invalid number of edges. Please try again.\n";
            continue;
        }

        numEdges = static_cast<unsigned int>(tempEdges);
        break;
    }
    return numEdges;
}

std::vector<std::pair<unsigned int, unsigned int>> getEdges(unsigned int vertices, unsigned int edges) {
    std::vector<std::pair<unsigned int, unsigned int>> edgeList;
    std::wstring input;
    unsigned int u, v;

    for (long i = 0; i < edges; ++i) {
        while (true) {
            std::wcout << L"Enter edge " << i + 1 << L" in format 'u v': ";
            std::getline(std::wcin, input);
            std::wstringstream ss(input);
            if (!(ss >> u >> v) || u < 1 || u > vertices || v < 1 || v > vertices) {
                std::wcout << L"Invalid edge. Please try again.\n";
                continue;
            }
            if (auto it = std::find(edgeList.begin(), edgeList.end(), std::make_pair(u, v)); it != edgeList.end()) {
                size_t index = std::distance(edgeList.begin(), it) + 1;
                std::wcerr << L"Error in graph structure: duplicate edge detected." << std::endl;
                std::wcerr << L"Edge cannot be repeated." << std::endl;
                std::wcerr << L"Previously entered edge index - " << index << L" and current index - " << (i + 1) << std::endl;
                std::wcerr << L"Please fix the graph structure or choose a correct file!" << std::endl;
                continue;
            }
            edgeList.emplace_back(u, v);
            break;
        }
    }

    return edgeList;
}
