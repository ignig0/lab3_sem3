#include <gtest/gtest.h>
#include "tsp_solver.hpp"

TEST(VertexIDTest, Constructor) {
    vertex_id v1;
    vertex_id v2(5);
    EXPECT_EQ(v1.v, 0);
    EXPECT_EQ(v2.v, 5);
}

TEST(VertexIDTest, Operators) {
    vertex_id v1(1), v2(2), v3(1);
    EXPECT_TRUE(v1 == v3);
    EXPECT_TRUE(v1 != v2);
    EXPECT_EQ((v1++).v, 1);
    EXPECT_EQ(v1.v, 2);
}

TEST(VertexDataTest, Constructor) {
    vertex_data v1;
    vertex_data v2("Test");
    EXPECT_EQ(v1.name, "");
    EXPECT_EQ(v2.name, "Test");
}

TEST(GraphVertexTest, Basic) {
    directed_graph_vertex<double> v(vertex_data("A"));
    EXPECT_EQ(v.data.name, "A");
    EXPECT_EQ(v.adjacency_list.get_length(), 0);
}

TEST(GraphVertexTest, AddEdges) {
    directed_graph_vertex<double> v(vertex_data("A"));
    array_sequence<double> w1, w2;
    w1.append(10.0); w1.append(15.0);
    w2.append(20.0); w2.append(25.0);
    
    v.add_outbound(vertex_id(1), w1);
    v.add_outbound(vertex_id(2), w2);
    
    EXPECT_EQ(v.adjacency_list.get_length(), 2);
    EXPECT_EQ(v.adjacency_list[0].first().v, 1);
    EXPECT_DOUBLE_EQ(v.adjacency_list[0].second()[0], 10.0);
}
TEST(GraphVertexTest, GetEdgeWeightValid) {
    directed_graph_vertex<double> v(vertex_data("A"));
    array_sequence<double> w;
    w.append(10.0);
    w.append(20.0);
    w.append(30.0);
    
    v.add_outbound(vertex_id(1), w);
    
    EXPECT_DOUBLE_EQ(v.get_edge_weight(vertex_id(1), 0), 10.0);
    EXPECT_DOUBLE_EQ(v.get_edge_weight(vertex_id(1), 1), 20.0);
    EXPECT_DOUBLE_EQ(v.get_edge_weight(vertex_id(1), 2), 30.0);
}

TEST(GraphVertexTest, GetEdgeWeightArcNotFound) {
    directed_graph_vertex<double> v(vertex_data("A"));
    array_sequence<double> w;
    w.append(10.0);
    
    v.add_outbound(vertex_id(1), w);
    
    EXPECT_THROW(v.get_edge_weight(vertex_id(2), 0), std::runtime_error);
}

TEST(GraphVertexTest, GetEdgeWeightTransportNotAvailable) {
    directed_graph_vertex<double> v(vertex_data("A"));
    array_sequence<double> w;
    w.append(10.0);
    w.append(20.0);
    
    v.add_outbound(vertex_id(1), w);
    
    EXPECT_THROW(v.get_edge_weight(vertex_id(1), 5), std::out_of_range);
}

TEST(GraphTest, Empty) {
    directed_graph<double> g;
    EXPECT_EQ(g.get_vertex_count(), 0);
}

TEST(GraphTest, AddVertices) {
    directed_graph<double> g;
    g.add_vertex(vertex_data("A"));
    g.add_vertex(vertex_data("B"));
    
    EXPECT_EQ(g.get_vertex_count(), 2);
    EXPECT_EQ(g.get_vertex(vertex_id(0))->data.name, "A");
    EXPECT_EQ(g.get_vertex(vertex_id(1))->data.name, "B");
}

TEST(GraphTest, AddArcs) {
    directed_graph<double> g;
    g.add_vertex(vertex_data("A"));
    g.add_vertex(vertex_data("B"));
    
    array_sequence<double> w;
    w.append(10.0); w.append(12.0);
    g.add_arc(vertex_id(0), vertex_id(1), w);
    
    EXPECT_EQ(g.get_vertex(vertex_id(0))->adjacency_list.get_length(), 1);
    EXPECT_EQ(g.get_vertex(vertex_id(1))->adjacency_list.get_length(), 0);
    EXPECT_DOUBLE_EQ(g.get_edge_weight(vertex_id(0), vertex_id(1), 0), 10.0);
}

TEST(TSPTest, EmptyGraph) {
    directed_graph<double> g;
    tsp_solver<double> solver(g);
    result<double> res = solver.solve(vertex_id(0), 0);
    EXPECT_FALSE(res.valid);
}

TEST(TSPTest, SingleVertex) {
    directed_graph<double> g;
    g.add_vertex(vertex_data("A"));
    array_sequence<double> w;
    w.append(0.0);
    g.add_arc(vertex_id(0), vertex_id(0), w);
    
    tsp_solver<double> solver(g);
    result<double> res = solver.solve(vertex_id(0), 0);
    EXPECT_TRUE(res.valid);
    EXPECT_DOUBLE_EQ(res.total_weight, 0.0);
    EXPECT_EQ(res.path.get_length(), 2);
}

TEST(TSPTest, TwoVertices) {
    directed_graph<double> g;
    g.add_vertex(vertex_data("A"));
    g.add_vertex(vertex_data("B"));
    
    array_sequence<double> w;
    w.append(10.0);
    g.add_arc(vertex_id(0), vertex_id(1), w);
    g.add_arc(vertex_id(1), vertex_id(0), w);
    
    tsp_solver<double> solver(g);
    result<double> res = solver.solve(vertex_id(0), 0);
    EXPECT_TRUE(res.valid);
    EXPECT_DOUBLE_EQ(res.total_weight, 20.0);
    EXPECT_EQ(res.path.get_length(), 3);
    EXPECT_EQ(res.path[0].v, 0);
    EXPECT_EQ(res.path[2].v, 0);
}

TEST(TSPTest, ThreeVertices) {
    directed_graph<double> g;
    for (int i = 0; i < 3; i++) g.add_vertex(vertex_data("V" + std::to_string(i)));
    
    array_sequence<double> w;
    w.append(10.0);
    g.add_arc(vertex_id(0), vertex_id(1), w);
    g.add_arc(vertex_id(1), vertex_id(2), w);
    g.add_arc(vertex_id(2), vertex_id(0), w);
    
    tsp_solver<double> solver(g);
    result<double> res = solver.solve(vertex_id(0), 0);
    EXPECT_TRUE(res.valid);
    EXPECT_DOUBLE_EQ(res.total_weight, 30.0);
    EXPECT_EQ(res.path.get_length(), 4);
    EXPECT_EQ(res.path[0].v, 0);
    EXPECT_EQ(res.path[3].v, 0);
}

TEST(TSPTest, DifferentTransport) {
    directed_graph<double> g;
    g.add_vertex(vertex_data("A"));
    g.add_vertex(vertex_data("B"));
    
    array_sequence<double> w;
    w.append(10.0); w.append(50.0);
    g.add_arc(vertex_id(0), vertex_id(1), w);
    g.add_arc(vertex_id(1), vertex_id(0), w);
    
    tsp_solver<double> solver(g);
    result<double> r1 = solver.solve(vertex_id(0), 0);
    result<double> r2 = solver.solve(vertex_id(0), 1);
    
    EXPECT_TRUE(r1.valid && r2.valid);
    EXPECT_DOUBLE_EQ(r1.total_weight, 20.0);
    EXPECT_DOUBLE_EQ(r2.total_weight, 100.0);
}

TEST(TSPTest, DisconnectedGraph) {
    directed_graph<double> g;
    g.add_vertex(vertex_data("A"));
    g.add_vertex(vertex_data("B"));
    g.add_vertex(vertex_data("C"));
    
    array_sequence<double> w;
    w.append(10.0);
    g.add_arc(vertex_id(0), vertex_id(1), w);
    g.add_arc(vertex_id(1), vertex_id(0), w);
    
    tsp_solver<double> solver(g);
    result<double> res = solver.solve(vertex_id(0), 0);
    
    EXPECT_FALSE(res.valid);
}

TEST(TSPTest, FourVertexSquare) {
    directed_graph<double> g;
    for (int i = 0; i < 4; i++) {
        g.add_vertex(vertex_data("V" + std::to_string(i)));
    }
    
    array_sequence<double> w;
    w.append(1.0);
    
    g.add_arc(vertex_id(0), vertex_id(1), w);
    g.add_arc(vertex_id(1), vertex_id(2), w);
    g.add_arc(vertex_id(2), vertex_id(3), w);
    g.add_arc(vertex_id(3), vertex_id(0), w);
    g.add_arc(vertex_id(1), vertex_id(0), w);
    g.add_arc(vertex_id(2), vertex_id(1), w);
    g.add_arc(vertex_id(3), vertex_id(2), w);
    g.add_arc(vertex_id(0), vertex_id(3), w);
    
    tsp_solver<double> solver(g);
    result<double> res = solver.solve(vertex_id(0), 0);
    
    EXPECT_TRUE(res.valid);
    EXPECT_EQ(res.path.get_length(), 5);
    EXPECT_DOUBLE_EQ(res.total_weight, 4.0);
    EXPECT_EQ(res.path[0].v, 0);
    EXPECT_EQ(res.path[4].v, 0);
}

TEST(TSPTest, CompleteFiveVertexGraph) {
    directed_graph<double> g;
    for (int i = 0; i < 5; i++) {
        g.add_vertex(vertex_data("V" + std::to_string(i)));
    }
    
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (i != j) {
                array_sequence<double> w;
                w.append(std::abs(i - j) * 10.0);
                g.add_arc(vertex_id(i), vertex_id(j), w);
            }
        }
    }
    
    tsp_solver<double> solver(g);
    result<double> res = solver.solve(vertex_id(0), 0);
    
    EXPECT_TRUE(res.valid);
    EXPECT_EQ(res.path.get_length(), 6);
    EXPECT_EQ(res.path[0].v, 0);
    EXPECT_EQ(res.path[5].v, 0);
}

TEST(TSPTest, UnavailableTransportType) {
    directed_graph<double> g;
    g.add_vertex(vertex_data("A"));
    g.add_vertex(vertex_data("B"));
    g.add_vertex(vertex_data("C"));
    
    array_sequence<double> w;
    w.append(10.0); 
    
    g.add_arc(vertex_id(0), vertex_id(1), w);
    g.add_arc(vertex_id(1), vertex_id(2), w);
    g.add_arc(vertex_id(2), vertex_id(0), w);
    
    tsp_solver<double> solver(g);
    result<double> res = solver.solve(vertex_id(0), 2); 
    
    EXPECT_FALSE(res.valid);
}

TEST(TSPTest, NoReturnPath) {
    directed_graph<double> g;
    g.add_vertex(vertex_data("A"));
    g.add_vertex(vertex_data("B"));
    g.add_vertex(vertex_data("C"));
    
    array_sequence<double> w;
    w.append(10.0);
    g.add_arc(vertex_id(0), vertex_id(1), w);
    g.add_arc(vertex_id(1), vertex_id(2), w);
    
    tsp_solver<double> solver(g);
    result<double> res = solver.solve(vertex_id(0), 0);
    
    EXPECT_FALSE(res.valid);
}

TEST(TSPTest, BicycleVsCar) {
    directed_graph<double> g;
    g.add_vertex(vertex_data("Home"));
    g.add_vertex(vertex_data("Work"));
    g.add_vertex(vertex_data("Shop"));
    
    array_sequence<double> w1, w2, w3;
    w1.append(5.0); w1.append(3.0); //велосипед и  машина
    w2.append(4.0); w2.append(2.0);
    w3.append(6.0); w3.append(4.0);
    
    g.add_arc(vertex_id(0), vertex_id(1), w1);
    g.add_arc(vertex_id(1), vertex_id(2), w2);
    g.add_arc(vertex_id(2), vertex_id(0), w3);
    
    tsp_solver<double> solver(g);
    result<double> bicycle = solver.solve(vertex_id(0), 0);
    result<double> car = solver.solve(vertex_id(0), 1);
    
    EXPECT_TRUE(bicycle.valid);
    EXPECT_TRUE(car.valid);
    EXPECT_DOUBLE_EQ(bicycle.total_weight, 15.0);
    EXPECT_DOUBLE_EQ(car.total_weight, 9.0);
}

TEST(TSPTest, AsymmetricThreeVertex) {
    directed_graph<double> g;
    g.add_vertex(vertex_data("V0"));
    g.add_vertex(vertex_data("V1"));
    g.add_vertex(vertex_data("V2"));
    
    array_sequence<double> w1, w2, w3, w4, w5;
    w1.append(1.0);   
    w2.append(2.0);  
    w3.append(100.0);  
    w4.append(1.0);    
    w5.append(5.0);  
    
    g.add_arc(vertex_id(0), vertex_id(1), w1);
    g.add_arc(vertex_id(0), vertex_id(2), w2);
    g.add_arc(vertex_id(1), vertex_id(2), w3);
    g.add_arc(vertex_id(2), vertex_id(1), w4);
    g.add_arc(vertex_id(1), vertex_id(0), w5);
    
    tsp_solver<double> solver(g);
    result<double> res = solver.solve(vertex_id(0), 0);
    
    EXPECT_TRUE(res.valid);
    EXPECT_DOUBLE_EQ(res.total_weight, 8.0); 
    EXPECT_EQ(res.path.get_length(), 4);
    EXPECT_EQ(res.path[0].v, 0);
    EXPECT_EQ(res.path[3].v, 0);
}