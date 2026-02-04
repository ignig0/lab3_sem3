#pragma once
#include "directed_graph.hpp"
#include <limits>

template<typename T>
struct result {
    array_sequence<vertex_id> path;
    T total_weight = T{};
    bool valid = false;
};

template<typename T>
class tsp_solver {
private:
    const directed_graph<T>& graph;
    
public:
    tsp_solver(const directed_graph<T>& g) : graph(g) {}
    
    result<T> solve(vertex_id start, int transport_type) {
        result<T> res;
        size_t n = graph.get_vertex_count();
        if (n == 0) return res;
        if (n == 1) {
            auto vertex = graph.get_vertex(start);
            const auto& adj_list = vertex->adjacency_list;
            T min_weight = std::numeric_limits<T>::infinity();
            bool found = false;
            
            for (int i = 0; i < adj_list.get_length(); i++) {
                if (adj_list[i].first().v == start.v) {
                    const auto& weights = adj_list[i].second();
                    if (transport_type < weights.get_length()) {
                        if (weights[transport_type] < min_weight) {
                            min_weight = weights[transport_type];
                            found = true;
                        }
                    }
                }
            }
            
            if (found) {
                res.path.append(start);
                res.path.append(start);
                res.total_weight = min_weight;
                res.valid = true;
            }
            return res;
        }

        size_t mask_count = 1 << n;
        array_sequence<T> dp;
        array_sequence<int> parent;
        
        for (size_t i = 0; i < mask_count * n; i++) {
            dp.append(std::numeric_limits<T>::infinity());
            parent.append(-1);
        }

        size_t start_idx = (1 << start.v) * n + start.v;
        dp[start_idx] = T{};
        
        for (size_t mask = 1; mask < mask_count; mask++) {
            for (size_t u = 0; u < n; u++) {
                size_t idx = mask * n + u;
                if (!(mask & (1 << u)) || dp[idx] == std::numeric_limits<T>::infinity()) 
                    continue;
                
                auto vertex = graph.get_vertex(vertex_id{u});
                const auto& adj_list = vertex->adjacency_list;
                
                for (int i = 0; i < adj_list.get_length(); i++) {
                    vertex_id v = adj_list[i].first();
                    const auto& weights = adj_list[i].second();
                    
                    if (transport_type >= weights.get_length() || (mask & (1 << v.v))) 
                        continue;
                    
                    T weight = weights[transport_type];
                    size_t new_mask = mask | (1 << v.v);
                    size_t new_idx = new_mask * n + v.v;
                    
                    if (dp[idx] + weight < dp[new_idx]) {
                        dp[new_idx] = dp[idx] + weight;
                        parent[new_idx] = u;
                    }
                }
            }
        }
        
        size_t full_mask = mask_count - 1;
        T min_cost = std::numeric_limits<T>::infinity();
        int last = -1;
        
        for (size_t u = 0; u < n; u++) {
            if (u == start.v) continue;
            size_t idx = full_mask * n + u;
            if (dp[idx] == std::numeric_limits<T>::infinity()) continue;
            
            auto vertex = graph.get_vertex(vertex_id{u});
            const auto& adj_list = vertex->adjacency_list;
            
            for (int i = 0; i < adj_list.get_length(); i++) {
                if (adj_list[i].first().v == start.v) {
                    const auto& weights = adj_list[i].second();
                    if (transport_type < weights.get_length()) {
                        T total = dp[idx] + weights[transport_type];
                        if (total < min_cost) {
                            min_cost = total;
                            last = u;
                        }
                    }
                }
            }
        }
        
        if (last == -1) return res;
        
        res.path = array_sequence<vertex_id>();
        for (size_t i = 0; i <= n; i++) res.path.append(vertex_id{0});
        res.total_weight = min_cost;
        res.valid = true;
        
        size_t current_mask = full_mask;
        int pos = n;
        res.path[pos--] = start;
        
        while (last != -1) {
            res.path[pos--] = vertex_id{static_cast<size_t>(last)};
            int prev = parent[current_mask * n + last];
            current_mask ^= (1 << last);
            last = prev;
        }
        
        return res;
    }
};
