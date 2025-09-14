#include "InstructionUtil.h"
#include <iostream>
#include <locale>
#include <conio.h>


using namespace std;

void printInstructions() {
    wcout.imbue(locale("en_US.UTF-8"));

    wcout << L"The program reads a directed graph from an input file.\n";
    wcout << L"The file should have the following structure:" << endl;

    wcout << L"-----------------------------------\n";
    wcout << L" n\t m\n";
    wcout << L" v1\t u1\n";
    wcout << L" v2\t u2\n";
    wcout << L"    ...\n";
    wcout << L" vm\t um\n";
    wcout << L"-----------------------------------" << endl;

    wcout << L"Where:" << endl;
    wcout << L"n  - number of vertices in the graph (integer, greater than 0)\n";
    wcout << L"m  - number of edges in the graph (integer, greater than 0)\n";
    wcout << L"v1 - starting vertex of edge 1 (1 <= v1 <= n)\n";
    wcout << L"u1 - ending vertex of edge 1 (1 <= u1 <= n)\n";
    wcout << L"Other edges follow similarly." << endl;

    wcout << L"-----------------------------------" << endl;
    wcout << L"Example file content:" << endl;
    wcout << L"4 5\n";
    wcout << L"1 2\n";
    wcout << L"2 3\n";
    wcout << L"3 4\n";
    wcout << L"4 1\n";
    wcout << L"2 4\n";
    wcout << L"-----------------------------------" << endl;

    wcout << L"The program will output the read graph as an edge list.\n";
}

void printUserOptions() {
    wcout.imbue(locale("en_US.UTF-8"));

    wcout << L"User options:\n";
    wcout << L"1. Create a graph file\n";
    wcout << L"2. Read a graph file\n";
    wcout << L"3. Exit the program\n";
    wcout << L"Select an option by entering the corresponding number.\n";
}

void printInitUserOptions() {
    wcout.imbue(locale("en_US.UTF-8"));

    wcout << L"User options:\n";
    wcout << L"1. Create a graph file\n";
    wcout << L"2. Read a graph file\n";
    wcout << L"3. Clear the initialized graph\n";
    wcout << L"4. Print the incidence matrix of the initialized graph\n";
    wcout << L"5. Print the adjacency matrix of the initialized graph\n";
    wcout << L"6. Print both incidence and adjacency matrices of the initialized graph\n";
    wcout << L"7. Exit the program\n";
    wcout << L"Select an option by entering the corresponding number.\n";
}

int handleUserInput() {
    while (true) {
        if (_kbhit()) {
            int key = _getch();
            switch (key) {
            case '1':
                wcout << L"You chose to create a graph file.\n";
                return ('1' - '0');
            case '2':
                wcout << L"You chose to read a graph file.\n";
                return ('2' - '0');
            case '3':
                wcout << L"You chose to exit the program.\n";
                return ('3' - '0');
            default:
                wcout << L"Invalid choice. Please try again.\n";
                break;
            }
        }
    }
    return ('0' - '0');
}

int handleInitUserInput() {
    while (true) {
        if (_kbhit()) {
            int key = _getch();
            switch (key) {
            case '1':
                wcout << L"You chose to create a graph file.\n";
                return ('1' - '0');
            case '2':
                wcout << L"You chose to read a graph file.\n";
                return ('2' - '0');
            case '3':
                wcout << L"You chose to clear the initialized graph.\n";
                return ('3' - '0');
            case '4':
                wcout << L"You chose to print the incidence matrix of the initialized graph.\n";
                return ('4' - '0');
            case '5':
                wcout << L"You chose to print the adjacency matrix of the initialized graph.\n";
                return ('5' - '0');
            case '6':
                wcout << L"You chose to print both incidence and adjacency matrices of the initialized graph.\n";
                return ('6' - '0');
            case '7':
                wcout << L"You chose to exit the program.\n";
                return ('7' - '0');
            default:
                wcout << L"Invalid choice. Please try again.\n";
                break;
            }
        }
    }
    return ('0' - '0');
}
