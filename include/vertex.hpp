#pragma once
#include "graph_id.hpp"
#include "vertex_data.hpp"
#include "sequences/array_sequence.hpp"
#include "pair.hpp"

template<typename T>
struct directed_graph_vertex {
    vertex_data data;
    array_sequence<pair<vertex_id, array_sequence<T>>> adjacency_list; 
    
    directed_graph_vertex(const vertex_data& data) : data(data) {}
    
    void add_outbound(vertex_id v, const array_sequence<T>& weights) {
        adjacency_list.append(pair<vertex_id, array_sequence<T>>(v, weights));
    }
    
    T get_edge_weight(vertex_id v, int transport_type) const {
        for (int i = 0; i < adjacency_list.get_length(); ++i) {
            if (adjacency_list[i].first().v == v.v) {
                const auto& weights = adjacency_list[i].second();
                if (transport_type < weights.get_length()) {
                    return weights[transport_type];
                }
                throw std::out_of_range("Transport type not available");
            }
        }
        throw std::runtime_error("Arc not found");
    }
};