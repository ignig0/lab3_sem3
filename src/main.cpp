#include <iostream>
#include <limits>
#include <chrono>
#include <fstream>
#include <ctime>
#include "tsp_solver.hpp"

directed_graph<double> graph;
result<double> current_result;
int current_transport = 0;

void clear_input() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

directed_graph<double> generate_connected_random_graph(int vertex_count, int transport_types, double density = 0.0) {
    directed_graph<double> g;
    
    for (int i = 0; i < vertex_count; ++i) {
        g.add_vertex(vertex_data("V" + std::to_string(i)));
    }
    
    for (int i = 1; i < vertex_count; ++i) {
        int prev = std::rand() % i;
        array_sequence<double> weights1;
        array_sequence<double> weights2;
        for (int t = 0; t < transport_types; ++t) {
            weights1.append(10 + (std::rand() % 90));
            weights2.append(10 + (std::rand() % 90));
        }
        g.add_arc(vertex_id(prev), vertex_id(i), weights1);
        g.add_arc(vertex_id(i), vertex_id(prev), weights2);
    }
    
    for (int i = 0; i < vertex_count; ++i) {
        for (int j = 0; j < vertex_count; ++j) {
            if (i != j && (std::rand() % 100) < (density * 100)) {
                array_sequence<double> weights;
                for (int t = 0; t < transport_types; ++t) {
                    weights.append(10 + (std::rand() % 90));
                }
                g.add_arc(vertex_id(i), vertex_id(j), weights);
            }
        }
    }
    
    return g;
}

directed_graph<double> generate_complete_graph(int vertex_count, int transport_types) {
    directed_graph<double> g;
    
    for (int i = 0; i < vertex_count; ++i) {
        g.add_vertex(vertex_data("City" + std::to_string(i)));
    }
    
    for (int i = 0; i < vertex_count; ++i) {
        for (int j = 0; j < vertex_count; ++j) {
            if (i != j) {
                array_sequence<double> weights;
                for (int t = 0; t < transport_types; ++t) {
                    weights.append(10 + (std::rand() % 90));
                }
                g.add_arc(vertex_id(i), vertex_id(j), weights);
            }
        }
    }
    
    return g;
}

directed_graph<double> create_city_graph() {
    directed_graph<double> g;
    
    g.add_vertex(vertex_data("Home"));
    g.add_vertex(vertex_data("Museum"));
    g.add_vertex(vertex_data("Park"));
    g.add_vertex(vertex_data("Mall"));
    g.add_vertex(vertex_data("Restaurant"));
    
    array_sequence<double> w1_forward; 
    w1_forward.append(50); w1_forward.append(25); w1_forward.append(35);
    g.add_arc(vertex_id(0), vertex_id(1), w1_forward);
    
    array_sequence<double> w1_back; 
    w1_back.append(55); w1_back.append(28); w1_back.append(38);
    g.add_arc(vertex_id(1), vertex_id(0), w1_back);
    
    array_sequence<double> w2_forward; 
    w2_forward.append(45); w2_forward.append(22); w2_forward.append(30);
    g.add_arc(vertex_id(0), vertex_id(4), w2_forward);
    
    array_sequence<double> w2_back; 
    w2_back.append(48); w2_back.append(24); w2_back.append(33);
    g.add_arc(vertex_id(4), vertex_id(0), w2_back);
    
    array_sequence<double> w3_forward; 
    w3_forward.append(35); w3_forward.append(18); w3_forward.append(25);
    g.add_arc(vertex_id(1), vertex_id(2), w3_forward);
    
    array_sequence<double> w3_back; 
    w3_back.append(38); w3_back.append(20); w3_back.append(28);
    g.add_arc(vertex_id(2), vertex_id(1), w3_back);
    
    array_sequence<double> w4_forward; 
    w4_forward.append(40); w4_forward.append(20); w4_forward.append(28);
    g.add_arc(vertex_id(1), vertex_id(3), w4_forward);
    
    array_sequence<double> w4_back; 
    w4_back.append(42); w4_back.append(21); w4_back.append(30);
    g.add_arc(vertex_id(3), vertex_id(1), w4_back);
    
    array_sequence<double> w5_forward; 
    w5_forward.append(30); w5_forward.append(15); w5_forward.append(22);
    g.add_arc(vertex_id(2), vertex_id(3), w5_forward);
    
    array_sequence<double> w5_back; 
    w5_back.append(33); w5_back.append(17); w5_back.append(24);
    g.add_arc(vertex_id(3), vertex_id(2), w5_back);
    
    array_sequence<double> w6_forward; 
    w6_forward.append(32); w6_forward.append(16); w6_forward.append(24);
    g.add_arc(vertex_id(3), vertex_id(4), w6_forward);
    
    array_sequence<double> w6_back; 
    w6_back.append(35); w6_back.append(18); w6_back.append(26);
    g.add_arc(vertex_id(4), vertex_id(3), w6_back);
    
    array_sequence<double> w7_forward; 
    w7_forward.append(38); w7_forward.append(19); w7_forward.append(27);
    g.add_arc(vertex_id(4), vertex_id(2), w7_forward);
    
    array_sequence<double> w7_back; 
    w7_back.append(40); w7_back.append(21); w7_back.append(29);
    g.add_arc(vertex_id(2), vertex_id(4), w7_back);
    
    return g;
}

directed_graph<double> create_manual_graph() {
    directed_graph<double> g;
    
    int vertices;
    std::cout << "Vertices count(1-20): ";
    std::cin >> vertices;
    if (std::cin.fail() || vertices < 1 || vertices > 20) 
        throw std::runtime_error("Invalid vertex count");
    
    int transport_types;
    std::cout << "Transport types count(1-10): ";
    std::cin >> transport_types;
    if (std::cin.fail() || transport_types < 1 || transport_types > 10) 
        throw std::runtime_error("Invalid transport types count");
    
    for (int i = 0; i < vertices; ++i) {
        bool name_valid = false;
        while (!name_valid) {
            std::string name;
            std::cout << "Vertex " << i << " name: ";
            std::cin >> name;
            
            if (std::cin.fail()) {
                clear_input();
                std::cout << "Error: Invalid input. Try again.\n";
                continue;
            }
            
            bool duplicate = false;
            for (int j = 0; j < i; ++j) {
                if (g.get_vertex(vertex_id(j))->data.name == name) {
                    duplicate = true;
                    break;
                }
            }
            
            if (duplicate) {
                std::cout << "Error: Vertex name '" << name << "' already exists. Try again.\n";
            } else {
                g.add_vertex(vertex_data(name));
                name_valid = true;
            }
        }
    }
    
    int arcs;
    std::cout << "Arcs count: ";
    std::cin >> arcs;
    if (std::cin.fail() || arcs < 0) 
        throw std::runtime_error("Invalid arc count");
    
    for (int i = 0; i < arcs; ++i) {
        bool arc_added = false;
        while (!arc_added) {
            try {
                std::string from_name, to_name;
                std::cout << "Arc " << i << " (from_name to_name): ";
                std::cin >> from_name >> to_name;
                
                if (std::cin.fail()) 
                    throw std::runtime_error("Invalid arc data");
                
               
                int from = -1, to = -1;
                for (int j = 0; j < vertices; ++j) {
                    auto v = g.get_vertex(vertex_id(j));
                    if (v->data.name == from_name) from = j;
                    if (v->data.name == to_name) to = j;
                }
                
                if (from == -1 || to == -1) 
                    throw std::runtime_error("Vertex not found: " + 
                        (from == -1 ? from_name : to_name));
                
                array_sequence<double> weights;
                std::cout << "  Weights (" << transport_types << " values): ";
                for (int t = 0; t < transport_types; ++t) {
                    double w;
                    std::cin >> w;
                    if (std::cin.fail()) 
                        throw std::runtime_error("Invalid weight");
                    weights.append(w);
                }
                
                g.add_arc(vertex_id(from), vertex_id(to), weights);
                arc_added = true;
                
            } catch (const std::exception& e) {
                clear_input();
                std::cout << "Error: " << e.what() << ". Try again.\n";
            }
        }
    }
        
    return g;
}

void create_graph() {
    while (true) {
        try {
            std::cout << "\nSelect graph type:\n";
            std::cout << "1. City graph (5 vertices)\n";
            std::cout << "2. Random graph\n";
            std::cout << "3. Complete graph\n";
            std::cout << "4. Manual input\n";
            std::cout << "Choice: ";
            
            int choice;
            std::cin >> choice;
            if (std::cin.fail() || choice < 1 || choice > 4) 
                throw std::runtime_error("Invalid choice");
            
            clear_input();
            if (choice == 1) {
                graph = create_city_graph();
            }
            else if (choice == 4) {
                graph = create_manual_graph();
            }
            else {
                int vertices;
                std::cout << "Vertices (3-20): ";
                std::cin >> vertices;
                if (std::cin.fail() || vertices < 3 || vertices > 20) 
                    throw std::runtime_error("Invalid vertex count");
                clear_input();
                
                int transport_types;
                std::cout << "Transport types (1-10): ";
                std::cin >> transport_types;
                if (std::cin.fail() || transport_types < 1 || transport_types > 10) 
                    throw std::runtime_error("Invalid transport types count");
                clear_input();
                
                if (choice == 2) {
                    double density;
                    std::cout << "Density (0.0-1.0): ";
                    std::cin >> density;
                    if (std::cin.fail() || density < 0.0 || density > 1.0) 
                        throw std::runtime_error("Invalid density");
                    graph = generate_connected_random_graph(vertices, transport_types, density);
                } else {
                    graph = generate_complete_graph(vertices, transport_types);
                }
            }
            
            std::cout << "Graph generated with " << graph.get_vertex_count() << " vertices\n";
            return;
        } catch (const std::exception& e) {
            clear_input();
            std::cout << "Error: " << e.what() << ". Try again.\n";
        }
    }
}

void solve_tsp() {
    if (graph.get_vertex_count() == 0) {
        std::cout << "Error: Empty graph\n";
        return;
    }
    if (graph.get_vertex_count() > 20) {
        std::cout << "Error: Graph too large (max 20 vertices)\n";
        return;
    }
    
    while (true) {
        try {
            int start;
            std::cout << "Start vertex (0-" << (graph.get_vertex_count()-1) << "): ";
            std::cin >> start;
            if (std::cin.fail() || start < 0 || start >= graph.get_vertex_count()) 
                throw std::runtime_error("Invalid vertex");
            
            std::cout << "Transport type (0-" << (graph.get_max_transport_types()-1) << "): ";
            std::cin >> current_transport;
            if (std::cin.fail() || current_transport < 0 || current_transport >= graph.get_max_transport_types()) 
                throw std::runtime_error("Invalid transport");
            
            auto start_time = std::chrono::high_resolution_clock::now();
            tsp_solver<double> solver(graph);
            current_result = solver.solve(vertex_id(start), current_transport);
            auto end_time = std::chrono::high_resolution_clock::now();
            
            double ms = std::chrono::duration<double, std::milli>(end_time - start_time).count();
            std::cout << "Solved in " << ms << " ms\n";
            return;
        } catch (const std::exception& e) {
            clear_input();
            std::cout << "Error: " << e.what() << ". Try again.\n";
        }
    }
}

void view_solution() {
    if (!current_result.valid) 
        throw std::runtime_error("No valid solution");
    
    std::cout << "\n=== SOLUTION ===\nRoute: ";
    for (size_t i = 0; i < current_result.path.get_length(); ++i) {
        std::cout << graph.get_vertex(current_result.path[i])->data.name;
        if (i < current_result.path.get_length() - 1) std::cout << " -> ";
    }
    std::cout << "\nTotal weight: " << current_result.total_weight << "\n";
}

void export_graph_dot() {
    if (graph.get_vertex_count() == 0) 
        throw std::runtime_error("No graph loaded");
    
    std::ofstream file("graph.dot");
    if (!file) throw std::runtime_error("Cannot create file");
    
    file << "digraph G {\n    rankdir=LR;\n    node [shape=circle];\n";
    
    for (size_t i = 0; i < graph.get_vertex_count(); ++i) {
        file << "    " << i << " [label=\"" << graph.get_vertex(vertex_id(i))->data.name << "\"];\n";
    }
    
    for (size_t i = 0; i < graph.get_vertex_count(); ++i) {
        auto vertex = graph.get_vertex(vertex_id(i));
        for (int k = 0; k < vertex->adjacency_list.get_length(); ++k) {
            vertex_id to = vertex->adjacency_list[k].first();
            const auto& weights = vertex->adjacency_list[k].second();
            file << "    " << i << " -> " << to.v << " [label=\"";
            for (int t = 0; t < weights.get_length(); ++t) {
                file << (int)weights[t];
                if (t < weights.get_length() - 1) file << ",";
            }
            file << "\"];\n";
        }
    }
    
    file << "}\n";
    file.close();
    std::cout << "Graph exported to graph.dot\n";

    std::cout << "Generating PNG...\n";
    int result = std::system("dot -Tpng graph.dot -o graph.png");
    
    if (result == 0) {
        std::cout << "Created: graph.png\n";
        std::system("start graph.png");
    } else {
        throw std::runtime_error("Failed to generate PNG");
    }
}

void export_solution_dot() {
    if (!current_result.valid) 
        throw std::runtime_error("No valid solution");
    
    std::ofstream file("solution.dot");
    if (!file) throw std::runtime_error("Cannot create file");
    
    file << "digraph TSP {\n    rankdir=LR;\n    node [shape=circle];\n";
    
    for (size_t i = 0; i < graph.get_vertex_count(); ++i) {
        file << "    " << i << " [label=\"" << graph.get_vertex(vertex_id(i))->data.name << "\"];\n";
    }
    
    for (size_t i = 0; i < graph.get_vertex_count(); ++i) {
        auto vertex = graph.get_vertex(vertex_id(i));
        for (int k = 0; k < vertex->adjacency_list.get_length(); ++k) {
            vertex_id to = vertex->adjacency_list[k].first();
            const auto& weights = vertex->adjacency_list[k].second();
            
            bool in_solution = false;
            for (size_t p = 0; p < current_result.path.get_length() - 1; ++p) {
                if (current_result.path[p].v == i && current_result.path[p + 1].v == to.v) {
                    in_solution = true;
                    break;
                }
            }
            
            file << "    " << i << " -> " << to.v << " [label=\"";
            for (int t = 0; t < weights.get_length(); ++t) {
                file << (int)weights[t];
                if (t < weights.get_length() - 1) file << ",";
            }
            file << "\"";
            if (in_solution) {
                file << ", color=red, penwidth=3";
            } else {
                file << ", color=gray";
            }
            file << "];\n";
        }
    }
    
    file << "}\n";
    file.close();
    std::cout << "Generating PNG...\n";
    int result = std::system("dot -Tpng solution.dot -o solution.png");
    
    if (result == 0) {
        std::cout << "Created: solution.png\n";
        std::system("start solution.png");
    } else {
        throw std::runtime_error("Failed to generate PNG");
    }
}

void print_graph() {
    if (graph.get_vertex_count() == 0) 
        throw std::runtime_error("No graph loaded");
    
    std::cout << "\n=== GRAPH STRUCTURE ===\nVertices: " << graph.get_vertex_count() << "\n\n";
    
    for (size_t i = 0; i < graph.get_vertex_count(); ++i) {
        auto vertex = graph.get_vertex(vertex_id(i));
        std::cout << "[" << i << "] " << vertex->data.name << ":\n";
        
        if (vertex->adjacency_list.get_length() == 0) {
            std::cout << "  (no outbound arcs)\n";
        } else {
            for (int k = 0; k < vertex->adjacency_list.get_length(); ++k) {
                vertex_id to = vertex->adjacency_list[k].first();
                const auto& weights = vertex->adjacency_list[k].second();
                std::cout << "  -> " << graph.get_vertex(to)->data.name << " (";
                for (int t = 0; t < weights.get_length(); ++t) {
                    std::cout << (int)weights[t];
                    if (t < weights.get_length() - 1) std::cout << ", ";
                }
                std::cout << ")\n";
            }
        }
        std::cout << "\n";
    }
}

int main() {
    std::srand(std::time(nullptr));
    while (true) {
        try {
            std::cout << "\n=== TSP Solver ===\n";
            std::cout << "1. Create_graph\n";
            
            if (graph.get_vertex_count() > 0) {
                std::cout << "2. View graph (text)\n";
                std::cout << "3. View graph (image)\n";
                std::cout << "4. Solve TSP\n";
                
                if (current_result.valid) {
                    std::cout << "5. View solution (text)\n";
                    std::cout << "6. View solution (image)\n";
                }
            }
            
            std::cout << "0. Exit\n";
            std::cout << "Choice: ";
            
            int choice;
            std::cin >> choice;
            
            if (std::cin.fail()) 
                throw std::runtime_error("Invalid input");
            clear_input();
            
            if (choice >= 2 && choice <= 6 && graph.get_vertex_count() == 0){
                throw std::runtime_error("Create  graph first (option 1)");
            }      
            if ((choice == 5 || choice == 6) && !current_result.valid) {
                throw std::runtime_error("Solve TSP first (option 4)");
            }      
            if (choice < 0 || choice > 6) {
                throw std::runtime_error("Invalid choice");
            }    
            switch (choice) {
                case 1: create_graph(); break;
                case 2: print_graph(); break;
                case 3: export_graph_dot(); break;
                case 4: solve_tsp(); break;
                case 5: view_solution(); break;
                case 6: export_solution_dot(); break;
                case 0: return 0;
                default: throw std::runtime_error("Invalid choice");
            }
        } catch (const std::exception& e) {
            if (std::cin.fail()) {
                std::cin.clear();  
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            std::cerr << "Error: " << e.what() << "\n";
        }
    }
}
