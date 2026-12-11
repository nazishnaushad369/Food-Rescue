#include "../include/graph.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Creates a new empty Adjacency Matrix Graph */
Graph* create_graph() {
    Graph* g = (Graph*)malloc(sizeof(Graph));
    if (g == NULL) {
        perror("Failed to allocate Graph");
        return NULL;
    }
    g->num_vertices = 0;
    for (int i = 0; i < MAX_VERTICES; i++) {
        for (int j = 0; j < MAX_VERTICES; j++) {
            g->adj_matrix[i][j] = 0.0;
        }
    }
    return g;
}

/* Helper index finder */
int find_vertex_index(Graph* g, const char* id) {
    for (int i = 0; i < g->num_vertices; i++) {
        if (strcmp(g->vertices[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

/* Inserts a vertex */
void add_vertex(Graph* g, const char* id, const char* name, const char* type) {
    if (g->num_vertices >= MAX_VERTICES) return;
    if (find_vertex_index(g, id) != -1) return;

    strcpy(g->vertices[g->num_vertices].id, id);
    strcpy(g->vertices[g->num_vertices].name, name);
    strcpy(g->vertices[g->num_vertices].type, type);
    g->num_vertices++;
}

/* Inserts an edge */
void add_edge(Graph* g, const char* from_id, const char* to_id, double weight) {
    int u = find_vertex_index(g, from_id);
    int v = find_vertex_index(g, to_id);
    if (u != -1 && v != -1) {
        g->adj_matrix[u][v] = weight;
        g->adj_matrix[v][u] = weight;
    }
}

/* Prints vertices */
void display_graph(Graph* g) {
    printf("\nRouting Network Vertices (%d total):\n", g->num_vertices);
    for (int i = 0; i < g->num_vertices; i++) {
        printf("  %s (%s) [%s]\n", g->vertices[i].id, g->vertices[i].name, g->vertices[i].type);
    }
}

/* BFS Traversal demonstrating Nearest NGO Discovery */
void bfs_traverse(Graph* g, const char* start_id) {
    int start = find_vertex_index(g, start_id);
    if (start == -1) {
        printf("[-] BFS Error: Start location %s not found.\n", start_id);
        return;
    }

    int visited[MAX_VERTICES] = {0};
    int queue[MAX_VERTICES];
    int parent[MAX_VERTICES];
    double distance[MAX_VERTICES];
    int front = 0, rear = 0;

    for (int i = 0; i < g->num_vertices; i++) {
        parent[i] = -1;
        distance[i] = 0.0;
    }

    visited[start] = 1;
    queue[rear++] = start;

    printf("\n--- Graph BFS Traversal (Nearest NGO Discovery) ---\n");
    printf("Starting Point: %s (%s)\n", start_id, g->vertices[start].name);
    
    int ngo_count = 0;
    while (front < rear) {
        int curr = queue[front++];
        
        // Discover connected NGOs
        if (strcmp(g->vertices[curr].type, "NGO") == 0 && curr != start) {
            ngo_count++;
            printf("  [%d] NGO: %s (%s) | Distance: %.1f km (via path: ", 
                   ngo_count, g->vertices[curr].id, g->vertices[curr].name, distance[curr]);
            
            // Reconstruct path
            int path[MAX_VERTICES];
            int path_len = 0;
            int temp = curr;
            while (temp != -1) {
                path[path_len++] = temp;
                temp = parent[temp];
            }
            for (int i = path_len - 1; i >= 0; i--) {
                printf("%s", g->vertices[path[i]].id);
                if (i > 0) printf(" -> ");
            }
            printf(")\n");
        }

        for (int i = 0; i < g->num_vertices; i++) {
            if (g->adj_matrix[curr][i] > 0.0 && !visited[i]) {
                visited[i] = 1;
                parent[i] = curr;
                distance[i] = distance[curr] + g->adj_matrix[curr][i];
                queue[rear++] = i;
            }
        }
    }
    if (ngo_count == 0) {
        printf("  No connected NGOs found starting from %s.\n", start_id);
    }
    printf("--------------------------------------------------\n");
}

/* Recursive DFS traversal implementation */
static void dfs_helper(Graph* g, int curr, int* visited) {
    visited[curr] = 1;
    printf(" -> %s (%s) [%s]", g->vertices[curr].id, g->vertices[curr].name, g->vertices[curr].type);

    for (int i = 0; i < g->num_vertices; i++) {
        if (g->adj_matrix[curr][i] > 0.0 && !visited[i]) {
            dfs_helper(g, i, visited);
        }
    }
}

void dfs_traverse(Graph* g, const char* start_id) {
    int start = find_vertex_index(g, start_id);
    if (start == -1) {
        printf("[-] DFS Error: Start location %s not found.\n", start_id);
        return;
    }

    int visited[MAX_VERTICES] = {0};
    printf("\n--- Graph DFS Traversal (Network Connectivity Exploration) ---\n");
    printf("Starting Point: %s (%s)\nPath:", start_id, g->vertices[start].name);
    dfs_helper(g, start, visited);
    printf("\n--------------------------------------------------------------\n");
}

