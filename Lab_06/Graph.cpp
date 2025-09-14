#include "Graph.h"

#include "GraphAdding.h"
#include "GraphReader.h"
#include "InstructionUtil.h"
#include <iostream>
#include <iomanip>
#include <thread>
#include <chrono>

// Private

unsigned int Graph::Introduction() {
    printInstructions();
    printUserOptions();
    return handleUserInput();
}

unsigned int Graph::Action() {
    printInstructions();
    printInitUserOptions();
    return handleInitUserInput();
}

void Graph::Clean() {
    this->N = 0;
    this->M = 0;
    this->E.clear();
}

// Public

void Graph::saveMatricesToFile() const {
    std::wcout.imbue(std::locale("en_US.UTF-8"));
    std::wstring filePath;
    std::wcout << L"Enter the path and filename to save the matrices: ";
    std::getline(std::wcin, filePath);

    std::wofstream outFile(filePath);
    if (!outFile.is_open()) {
        std::wcerr << L"Failed to open the file for writing!\n";
        return;
    }
    outFile.imbue(std::locale("en_US.UTF-8"));

    outFile << L"Incidence Matrix:\n";
    std::vector<std::vector<int>> incidenceMatrix(N, std::vector<int>(E.size(), 0));
    for (size_t i = 0; i < E.size(); ++i) {
        unsigned int u = E[i].first - 1;
        unsigned int v = E[i].second - 1;
        if (u == v) incidenceMatrix[u][i] = 2;
        else {
            incidenceMatrix[u][i] = -1;
            incidenceMatrix[v][i] = 1;
        }
    }
    for (size_t i = 0; i < N; ++i) {
        for (size_t j = 0; j < E.size(); ++j)
            outFile << incidenceMatrix[i][j] << L" ";
        outFile << L"\n";
    }

    outFile << L"\nAdjacency Matrix:\n";
    std::vector<std::vector<int>> adjacencyMatrix(N, std::vector<int>(N, 0));
    for (const auto& edge : E) {
        unsigned int u = edge.first - 1;
        unsigned int v = edge.second - 1;
        adjacencyMatrix[u][v] = 1;
    }
    for (size_t i = 0; i < N; ++i) {
        for (size_t j = 0; j < N; ++j)
            outFile << adjacencyMatrix[i][j] << L" ";
        outFile << L"\n";
    }

    outFile.close();
    std::wcout << L"Matrices successfully saved to file: " << filePath << std::endl;
}

void Graph::makeAction() {
    if (this->N == 0) {
        unsigned int action = this->Introduction();
        switch (action) {
        case 1:
            return CreateGraph::Create(*this);
        case 2:
            return GraphReader::ReadGraph(*this);
        case 3:
            return;
        }
    }
    else {
        unsigned int action = this->Action();
        switch (action) {
        case 1:
            return CreateGraph::Create(*this);
        case 2:
            this->Clean();
            return GraphReader::ReadGraph(*this);
        case 3:
            this->Clean();
            return this->makeAction();
        case 4:
            this->printIncidenceMatrix();
            this->saveMatricesToFile();
            std::this_thread::sleep_for(std::chrono::milliseconds(10'000));
            return this->makeAction();
        case 5:
            this->printAdjacencyMatrix();
            this->saveMatricesToFile();
            std::this_thread::sleep_for(std::chrono::milliseconds(10'000));
            return this->makeAction();
        case 6:
            this->printIncidenceMatrix();
            this->printAdjacencyMatrix();
            this->saveMatricesToFile();
            std::this_thread::sleep_for(std::chrono::milliseconds(10'000));
            return this->makeAction();
        case 7:
            return;
        }
    }
}


void Graph::printIncidenceMatrix() const {
    std::vector<std::vector<int>> incidenceMatrix(N, std::vector<int>(E.size(), 0));

    for (size_t i = 0; i < E.size(); ++i) {
        unsigned int u = E[i].first - 1;
        unsigned int v = E[i].second - 1;

        if (u == v) {
            incidenceMatrix[u][i] = 2;
        }
        else {
            incidenceMatrix[u][i] = -1;
            incidenceMatrix[v][i] = 1;
        }
    }

    std::wcout << L"Incidence Matrix:" << std::endl;

    std::wcout << std::setw(6) << L" ";
    for (size_t i = 0; i < E.size(); ++i) {
        std::wcout << std::setw(6) << L"e" << (i + 1);
    }
    std::wcout << std::endl;

    std::wcout << std::wstring(6, '-') << std::wstring(7 * E.size(), '-') << std::endl;

    for (size_t i = 0; i < N; ++i) {
        std::wcout << std::setw(4) << L"v" << i + 1 << L"|";
        for (size_t j = 0; j < E.size(); ++j) {
            std::wcout << std::setw(7) << incidenceMatrix[i][j];
        }
        std::wcout << std::endl;
    }
}

void Graph::printAdjacencyMatrix() const {
    std::vector<std::vector<int>> adjacencyMatrix(N, std::vector<int>(N, 0));

    for (const auto& edge : E) {
        unsigned int u = edge.first - 1;
        unsigned int v = edge.second - 1;

        adjacencyMatrix[u][v] = 1;
    }

    std::wcout << L"Adjacency Matrix:" << std::endl;

    std::wcout << std::setw(5) << " ";
    for (size_t i = 0; i < N; ++i) {
        std::wcout << std::setw(4) << L"v" << (i + 1);
    }
    std::wcout << std::endl;

    std::wcout << std::wstring(5, '-') << std::wstring(5 * N, '-') << std::endl;

    for (size_t i = 0; i < N; ++i) {
        std::wcout << std::setw(3) << L"v" << i + 1 << "|";
        for (size_t j = 0; j < N; ++j) {
            std::wcout << std::setw(5) << adjacencyMatrix[i][j];
        }
        std::wcout << std::endl;
    }
}


Graph::Graph() : N(0), M(0) {
    this->makeAction();
}
