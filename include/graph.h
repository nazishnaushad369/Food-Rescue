#ifndef GRAPH_H
#define GRAPH_H

#include "system_types.h"

#define MAX_VERTICES 20

typedef struct {
    char id[15];
    char name[100];
    char type[20]; /* "DONOR", "NGO", "HUB" */
} Vertex;

typedef struct {
    Vertex vertices[MAX_VERTICES];
    double adj_matrix[MAX_VERTICES][MAX_VERTICES];
    int num_vertices;
} Graph;

Graph* create_graph();
void add_vertex(Graph* g, const char* id, const char* name, const char* type);
void add_edge(Graph* g, const char* from_id, const char* to_id, double weight);
int find_vertex_index(Graph* g, const char* id);
void display_graph(Graph* g);
void bfs_traverse(Graph* g, const char* start_id);
void dfs_traverse(Graph* g, const char* start_id);

#endif /* GRAPH_H */
