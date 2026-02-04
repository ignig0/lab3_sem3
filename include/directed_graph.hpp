#pragma once
#include "vertex.hpp"
#include "sequences/array_sequence.hpp"
#include <memory>

template<typename T>
class directed_graph {
private:
    array_sequence<std::shared_ptr<directed_graph_vertex<T>>> vertices;
    
public:
    void add_vertex(const vertex_data& content) {
        vertices.append(std::make_shared<directed_graph_vertex<T>>(content));
    }
    
    void add_arc(vertex_id from, vertex_id to, const array_sequence<T>& weights) {
        if (from.v >= vertices.get_length() || to.v >= vertices.get_length()) {
            throw std::out_of_range("Vertex does not exist");
        }
        vertices[from.v]->add_outbound(to, weights);
    }
    
    std::shared_ptr<directed_graph_vertex<T>> get_vertex(vertex_id id) const {
        if (id.v >= vertices.get_length()) {
            throw std::out_of_range("Vertex does not exist");
        }
        return vertices[id.v];
    }
    
    size_t get_vertex_count() const {
        return vertices.get_length();
    }
    
    size_t get_max_transport_types() const {
        size_t max_types = 0;
        for (size_t i = 0; i < vertices.get_length(); ++i) {
            const auto& adj_list = vertices[i]->adjacency_list;
            for (int k = 0; k < adj_list.get_length(); ++k) {
                const auto& weights = adj_list[k].second();
                if (weights.get_length() > max_types) {
                    max_types = weights.get_length();
                }
            }
        }
        return max_types;
    }
    
    T get_edge_weight(vertex_id from, vertex_id to, int transport_type) const {
        return vertices[from.v]->get_edge_weight(to, transport_type);
    }
};