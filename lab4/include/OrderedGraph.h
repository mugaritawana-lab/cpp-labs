#pragma once

#include <algorithm>
#include <cstddef>
#include <functional>
#include <iterator>
#include <ostream>
#include <istream>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace lab4 {

template <typename T>
class OrderedGraph {
public:
    using value_type = T;
    using Edge = std::pair<T, T>;
    using size_type = std::size_t;
    using VertexContainer = std::set<T>;
    using EdgeContainer = std::set<Edge>;
    using IncidentEdgeRange = std::set<Edge>;
    using AdjacentVertexRange = std::set<T>;
    using VertexIterator = typename VertexContainer::iterator;
    using ConstVertexIterator = typename VertexContainer::const_iterator;
    using EdgeIterator = typename EdgeContainer::iterator;
    using ConstEdgeIterator = typename EdgeContainer::const_iterator;
    using ReverseVertexIterator = typename VertexContainer::reverse_iterator;
    using ConstReverseVertexIterator = typename VertexContainer::const_reverse_iterator;
    using ReverseEdgeIterator = typename EdgeContainer::reverse_iterator;
    using ConstReverseEdgeIterator = typename EdgeContainer::const_reverse_iterator;

    OrderedGraph() = default;
    OrderedGraph(const OrderedGraph&) = default;
    OrderedGraph& operator=(const OrderedGraph&) = default;
    ~OrderedGraph() = default;

    bool empty() const noexcept { return vertices_.empty(); }
    void clear() noexcept { edges_.clear(); vertices_.clear(); }

    size_type vertexCount() const noexcept { return vertices_.size(); }
    size_type edgeCount() const noexcept { return edges_.size(); }

    VertexIterator begin() noexcept { return vertices_.begin(); }
    VertexIterator end() noexcept { return vertices_.end(); }
    ConstVertexIterator begin() const noexcept { return vertices_.begin(); }
    ConstVertexIterator end() const noexcept { return vertices_.end(); }
    ConstVertexIterator cbegin() const noexcept { return vertices_.cbegin(); }
    ConstVertexIterator cend() const noexcept { return vertices_.cend(); }

    ReverseVertexIterator rbegin() noexcept { return vertices_.rbegin(); }
    ReverseVertexIterator rend() noexcept { return vertices_.rend(); }
    ConstReverseVertexIterator rbegin() const noexcept { return vertices_.rbegin(); }
    ConstReverseVertexIterator rend() const noexcept { return vertices_.rend(); }

    EdgeIterator edgesBegin() noexcept { return edges_.begin(); }
    EdgeIterator edgesEnd() noexcept { return edges_.end(); }
    ConstEdgeIterator edgesBegin() const noexcept { return edges_.begin(); }
    ConstEdgeIterator edgesEnd() const noexcept { return edges_.end(); }

    ReverseEdgeIterator edgesRBegin() noexcept { return edges_.rbegin(); }
    ReverseEdgeIterator edgesREnd() noexcept { return edges_.rend(); }
    ConstReverseEdgeIterator edgesRBegin() const noexcept { return edges_.rbegin(); }
    ConstReverseEdgeIterator edgesREnd() const noexcept { return edges_.rend(); }

    bool contains(const T& vertex) const {
        return vertices_.find(vertex) != vertices_.end();
    }

    bool hasEdge(const T& a, const T& b) const {
        return edges_.find(makeEdge(a, b)) != edges_.end();
    }

    void addVertex(const T& vertex) {
        vertices_.insert(vertex);
    }

    void addEdge(const T& a, const T& b) {
        if (a == b) throw std::invalid_argument("Self-loops are not allowed.");
        if (!contains(a) || !contains(b))
            throw std::invalid_argument("Both edge endpoints must exist.");
        if (!edges_.insert(makeEdge(a, b)).second)
            throw std::invalid_argument("Edge already exists.");
    }

    void removeVertex(const T& vertex) {
        if (!vertices_.erase(vertex))
            throw std::out_of_range("Vertex does not exist.");

        for (auto it = edges_.begin(); it != edges_.end();) {
            if (it->first == vertex || it->second == vertex)
                it = edges_.erase(it);
            else
                ++it;
        }
    }

    void removeEdge(const T& a, const T& b) {
        if (!edges_.erase(makeEdge(a, b)))
            throw std::out_of_range("Edge does not exist.");
    }

    VertexIterator removeVertex(VertexIterator it) {
        if (it == vertices_.end())
            throw std::out_of_range("Invalid vertex iterator.");
        T value = *it;
        auto next = std::next(it);
        removeVertex(value);
        return next;
    }

    EdgeIterator removeEdge(EdgeIterator it) {
        if (it == edges_.end())
            throw std::out_of_range("Invalid edge iterator.");
        return edges_.erase(it);
    }

    size_type degree(const T& vertex) const {
        if (!contains(vertex))
            throw std::out_of_range("Vertex does not exist.");
        return static_cast<size_type>(std::count_if(
            edges_.begin(), edges_.end(),
            [&](const Edge& edge) {
                return edge.first == vertex || edge.second == vertex;
            }));
    }

    size_type degree(const Edge& edge) const {
        if (!hasEdge(edge.first, edge.second))
            throw std::out_of_range("Edge does not exist.");
        return 2;
    }

    std::vector<Edge> incidentEdges(const T& vertex) const {
        if (!contains(vertex))
            throw std::out_of_range("Vertex does not exist.");
        std::vector<Edge> result;
        for (const auto& edge : edges_)
            if (edge.first == vertex || edge.second == vertex)
                result.push_back(edge);
        return result;
    }

    std::vector<T> adjacentVertices(const T& vertex) const {
        if (!contains(vertex))
            throw std::out_of_range("Vertex does not exist.");
        std::vector<T> result;
        for (const auto& edge : edges_) {
            if (edge.first == vertex) result.push_back(edge.second);
            else if (edge.second == vertex) result.push_back(edge.first);
        }
        std::sort(result.begin(), result.end());
        return result;
    }

    IncidentEdgeRange incidentEdgeRange(const T& vertex) const {
        const auto edges = incidentEdges(vertex);
        return IncidentEdgeRange(edges.begin(), edges.end());
    }

    AdjacentVertexRange adjacentVertexRange(const T& vertex) const {
        const auto vertices = adjacentVertices(vertex);
        return AdjacentVertexRange(vertices.begin(), vertices.end());
    }

    friend bool operator==(const OrderedGraph& a, const OrderedGraph& b) {
        return a.vertices_ == b.vertices_ && a.edges_ == b.edges_;
    }
    friend bool operator!=(const OrderedGraph& a, const OrderedGraph& b) {
        return !(a == b);
    }
    friend bool operator<(const OrderedGraph& a, const OrderedGraph& b) {
        if (a.vertices_ != b.vertices_)
            return a.vertices_ < b.vertices_;
        return a.edges_ < b.edges_;
    }
    friend bool operator>(const OrderedGraph& a, const OrderedGraph& b) {
        return b < a;
    }
    friend bool operator<=(const OrderedGraph& a, const OrderedGraph& b) {
        return !(b < a);
    }
    friend bool operator>=(const OrderedGraph& a, const OrderedGraph& b) {
        return !(a < b);
    }

    friend std::ostream& operator<<(std::ostream& out, const OrderedGraph& graph) {
        out << "Vertices: ";
        std::for_each(graph.begin(), graph.end(),
            [&](const T& vertex) { out << vertex << ' '; });
        out << "\nEdges: ";
        std::for_each(graph.edgesBegin(), graph.edgesEnd(),
            [&](const Edge& edge) {
                out << '(' << edge.first << ", " << edge.second << ") ";
            });
        return out;
    }

private:
    VertexContainer vertices_;
    EdgeContainer edges_;

    static Edge makeEdge(const T& a, const T& b) {
        return b < a ? Edge{b, a} : Edge{a, b};
    }
};


template <typename T>
std::istream& operator>>(std::istream& in, OrderedGraph<T>& graph) {
    std::size_t vertexCount = 0;
    std::size_t edgeCount = 0;

    if (!(in >> vertexCount)) return in;

    OrderedGraph<T> temporary;

    try {
        for (std::size_t i = 0; i < vertexCount; ++i) {
            T vertex{};
            if (!(in >> vertex)) return in;
            temporary.addVertex(vertex);
        }

        if (!(in >> edgeCount)) return in;

        for (std::size_t i = 0; i < edgeCount; ++i) {
            T first{}, second{};
            if (!(in >> first >> second)) return in;
            temporary.addEdge(first, second);
        }
    } catch (const std::exception&) {
        in.setstate(std::ios::failbit);
        return in;
    }

    graph = temporary;
    return in;
}

} // namespace lab4
