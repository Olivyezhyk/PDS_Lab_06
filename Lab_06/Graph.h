#pragma once

#include <vector>
#include <utility>
#include <string>

class Graph {
private:
    size_t N, M;  
    std::vector<std::pair<unsigned int, unsigned int>> E; 

    unsigned int Introduction();   
    unsigned int Action();        

    void Clean();

public:
    Graph();

    void makeAction(); 

    void setVerticesCount(const unsigned int& N) { this->N = N; }
    void setEdgesCount(const unsigned int& M) { this->M = M; }
    void setEdges(const std::vector<std::pair<unsigned int, unsigned int>>& E) { this->E = E; }

    void printIncidenceMatrix() const;
    void printAdjacencyMatrix() const;

    void saveMatricesToFile() const;
};
