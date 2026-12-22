#include "Sorting.h"
#include "OrderedGraph.h"

#include <gtest/gtest.h>
#include <vector>
#include <string>

using namespace lab4;

TEST(ShellSortTest, SortsVector) {
    std::vector<int> values{5, -2, 9, 1, 0};
    shellSort(values);
    EXPECT_EQ(values, (std::vector<int>{-2, 0, 1, 5, 9}));
}

TEST(ShellSortTest, SortsArray) {
    int values[]{4, 2, 3, 1};
    shellSort(values);
    EXPECT_EQ(values[0], 1);
    EXPECT_EQ(values[3], 4);
}

TEST(ShellSortTest, SupportsDescendingOrder) {
    std::vector<int> values{1, 3, 2};
    shellSort(values, std::greater<int>{});
    EXPECT_EQ(values, (std::vector<int>{3, 2, 1}));
}

TEST(RadixSortTest, SortsSignedIntegers) {
    std::vector<int> values{170, -45, 75, -90, 802, 24, 2, 66};
    lsdRadixSort(values, [](int value) { return value; });
    EXPECT_EQ(values, (std::vector<int>{-90, -45, 2, 24, 66, 75, 170, 802}));
}

TEST(RadixSortTest, SortsArray) {
    int values[]{9, 1, 5, 3};
    lsdRadixSort(values, [](int value) { return value; });
    EXPECT_EQ(values[0], 1);
    EXPECT_EQ(values[3], 9);
}

struct Student {
    int id;
    std::string name;
};

TEST(SortingCustomTypeTest, SortsStudentsById) {
    std::vector<Student> students{{30, "A"}, {10, "B"}, {20, "C"}};
    shellSort(students, [](const Student& a, const Student& b) {
        return a.id < b.id;
    });
    EXPECT_EQ(students[0].id, 10);
    EXPECT_EQ(students[2].id, 30);
}

TEST(SortingCustomTypeTest, RadixSortsStudentsById) {
    std::vector<Student> students{{30, "A"}, {10, "B"}, {20, "C"}};
    lsdRadixSort(students, [](const Student& student) { return student.id; });
    EXPECT_EQ(students[0].id, 10);
    EXPECT_EQ(students[2].id, 30);
}

TEST(OrderedGraphTest, AddsVerticesAndEdges) {
    OrderedGraph<int> graph;
    graph.addVertex(1);
    graph.addVertex(2);
    graph.addEdge(1, 2);
    EXPECT_EQ(graph.vertexCount(), 2);
    EXPECT_EQ(graph.edgeCount(), 1);
    EXPECT_TRUE(graph.hasEdge(2, 1));
}

TEST(OrderedGraphTest, RejectsInvalidEdges) {
    OrderedGraph<int> graph;
    graph.addVertex(1);
    EXPECT_THROW(graph.addEdge(1, 2), std::invalid_argument);
    graph.addVertex(2);
    EXPECT_THROW(graph.addEdge(1, 1), std::invalid_argument);
    graph.addEdge(1, 2);
    EXPECT_THROW(graph.addEdge(1, 2), std::invalid_argument);
}

TEST(OrderedGraphTest, CalculatesDegreesAndNeighbors) {
    OrderedGraph<int> graph;
    graph.addVertex(1);
    graph.addVertex(2);
    graph.addVertex(3);
    graph.addEdge(1, 2);
    graph.addEdge(1, 3);

    EXPECT_EQ(graph.degree(1), 2);
    EXPECT_EQ(graph.degree(OrderedGraph<int>::Edge{1, 2}), 2);
    EXPECT_EQ(graph.adjacentVertices(1), (std::vector<int>{2, 3}));
    EXPECT_EQ(graph.incidentEdges(1).size(), 2);
}

TEST(OrderedGraphTest, RemovesVerticesAndEdges) {
    OrderedGraph<int> graph;
    graph.addVertex(1);
    graph.addVertex(2);
    graph.addVertex(3);
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);

    graph.removeEdge(1, 2);
    EXPECT_EQ(graph.edgeCount(), 1);
    graph.removeVertex(2);
    EXPECT_EQ(graph.vertexCount(), 2);
    EXPECT_EQ(graph.edgeCount(), 0);
    EXPECT_THROW(graph.removeVertex(2), std::out_of_range);
}

TEST(OrderedGraphTest, CopiesAndComparesGraphs) {
    OrderedGraph<int> first;
    first.addVertex(1);
    first.addVertex(2);
    first.addEdge(1, 2);

    OrderedGraph<int> second(first);
    EXPECT_EQ(first, second);

    second.addVertex(3);
    EXPECT_NE(first, second);
    EXPECT_LT(first, second);

    OrderedGraph<int> third;
    third = first;
    EXPECT_EQ(first, third);
}

TEST(OrderedGraphTest, ClearsGraphAndStreamsIt) {
    OrderedGraph<int> graph;
    graph.addVertex(1);
    graph.addVertex(2);
    graph.addEdge(1, 2);

    std::ostringstream output;
    output << graph;
    EXPECT_NE(output.str().find("Vertices:"), std::string::npos);
    EXPECT_NE(output.str().find("Edges:"), std::string::npos);

    graph.clear();
    EXPECT_TRUE(graph.empty());
    EXPECT_EQ(graph.edgeCount(), 0);
}

TEST(OrderedGraphTest, SupportsIterators) {
    OrderedGraph<int> graph;
    graph.addVertex(1);
    graph.addVertex(2);
    graph.addVertex(3);
    graph.addEdge(1, 2);

    EXPECT_EQ(*graph.begin(), 1);
    EXPECT_EQ(*graph.rbegin(), 3);
    EXPECT_EQ(graph.edgesBegin()->first, 1);

    auto edge = graph.edgesBegin();
    graph.removeEdge(edge);
    EXPECT_EQ(graph.edgeCount(), 0);

    auto vertex = graph.begin();
    graph.removeVertex(vertex);
    EXPECT_FALSE(graph.contains(1));
}


TEST(OrderedGraphTest, ThrowsForMissingDegreeAndNeighbors) {
    OrderedGraph<int> graph;
    graph.addVertex(1);
    EXPECT_THROW(graph.degree(99), std::out_of_range);
    EXPECT_THROW(graph.adjacentVertices(99), std::out_of_range);
    EXPECT_THROW(graph.incidentEdges(99), std::out_of_range);
    EXPECT_THROW(graph.degree(OrderedGraph<int>::Edge{1, 99}), std::out_of_range);
    EXPECT_THROW(graph.removeEdge(1, 99), std::out_of_range);
}



TEST(OrderedGraphTest, SupportsIncidentAndAdjacentRanges) {
    OrderedGraph<int> graph;
    graph.addVertex(1);
    graph.addVertex(2);
    graph.addVertex(3);
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);

    auto incident = graph.incidentEdgeRange(2);
    EXPECT_EQ(incident.size(), 2);
    EXPECT_EQ(incident.begin()->first, 1);
    EXPECT_EQ(incident.rbegin()->second, 3);

    auto adjacent = graph.adjacentVertexRange(2);
    EXPECT_EQ(adjacent.size(), 2);
    EXPECT_EQ(*adjacent.begin(), 1);
    EXPECT_EQ(*adjacent.rbegin(), 3);
}

TEST(OrderedGraphTest, SupportsConstAndReverseIterators) {
    OrderedGraph<int> graph;
    graph.addVertex(1);
    graph.addVertex(2);
    graph.addVertex(3);
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);

    const auto& constGraph = graph;
    EXPECT_EQ(*constGraph.cbegin(), 1);
    EXPECT_EQ(*constGraph.rbegin(), 3);
    EXPECT_EQ(constGraph.edgesRBegin()->second, 3);

    auto it = graph.begin();
    ++it;
    EXPECT_EQ(*it, 2);
    --it;
    EXPECT_EQ(*it, 1);

    auto edgeIt = graph.edgesBegin();
    ++edgeIt;
    EXPECT_EQ(edgeIt->first, 2);
    --edgeIt;
    EXPECT_EQ(edgeIt->first, 1);
}


TEST(OrderedGraphTest, ReadsGraphFromStream) {
    std::istringstream input("3 1 2 3 2 1 2 2 3");
    lab4::OrderedGraph<int> graph;

    input >> graph;

    EXPECT_FALSE(input.fail());
    EXPECT_EQ(graph.vertexCount(), 3);
    EXPECT_EQ(graph.edgeCount(), 2);
    EXPECT_TRUE(graph.hasEdge(1, 2));
    EXPECT_TRUE(graph.hasEdge(2, 3));
}
