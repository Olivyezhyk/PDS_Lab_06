#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_06/Graph.cpp" 

#include <fstream>
#include <sstream>

void printInstructions() {}
void printUserOptions() {}
void printInitUserOptions() {}
int handleUserInput() { return 3; }
int handleInitUserInput() { return 7; }

void CreateGraph::Create(Graph) {}
void GraphReader::ReadGraph(Graph) {}

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(GraphTests)
    {
    public:

        TEST_METHOD(TestSaveMatricesToFile)
        {
            Graph g;

            std::wstring filePath = L"test_graph_output.txt";
            std::wistringstream fakeInput(filePath + L"\n");
            std::wcin.rdbuf(fakeInput.rdbuf());

            g.saveMatricesToFile();

            std::wifstream in(filePath);
            Assert::IsTrue(in.is_open(), L"File was not created!");

            std::wstring line;
            bool hasContent = false;
            while (std::getline(in, line))
            {
                if (!line.empty()) {
                    hasContent = true;
                    break;
                }
            }
            Assert::IsTrue(hasContent, L"File is empty!");
        }
    };
}
