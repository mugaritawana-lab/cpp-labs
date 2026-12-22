#include "Sorting.h"
#include "OrderedGraph.h"

#include <iostream>
#include <vector>
#include <limits>

using namespace lab4;

void sortingDemo() {
    std::vector<int> values{34, -5, 12, 0, 8, -20};
    shellSort(values);

    std::cout << "Shell Sort: ";
    for (int value : values) std::cout << value << ' ';
    std::cout << '\n';

    std::vector<int> numbers{170, 45, 75, -90, 802, 24, 2, 66};
    lsdRadixSort(numbers, [](int value) { return value; });

    std::cout << "LSD Radix Sort: ";
    for (int value : numbers) std::cout << value << ' ';
    std::cout << '\n';
}

void graphDemo() {
    OrderedGraph<int> graph;

    graph.addVertex(1);
    graph.addVertex(2);
    graph.addVertex(3);
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);

    std::cout << graph << '\n';
    std::cout << "Degree of vertex 2: " << graph.degree(2) << '\n';
}

int main() {
    int choice = 0;

    do {
        std::cout << "\n=== Lab 4: Generic Programming ===\n"
                  << "1. Sorting demonstration\n"
                  << "2. Undirected graph demonstration\n"
                  << "0. Exit\n"
                  << "Choice: ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input.\n";
            continue;
        }

        try {
            switch (choice) {
                case 1: sortingDemo(); break;
                case 2: graphDemo(); break;
                case 0: std::cout << "Goodbye.\n"; break;
                default: std::cout << "Invalid choice.\n";
            }
        } catch (const std::exception& error) {
            std::cout << "Error: " << error.what() << '\n';
        }
    } while (choice != 0);

    return 0;
}
