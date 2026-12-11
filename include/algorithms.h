#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "system_types.h"
#include "graph.h"
#include "hashmap.h"

#define MAX_ALGO_ITEMS 50
#define MAX_DP_CAPACITY 300
#define MAX_STEPS_LOG 4096

/* --- 1. Greedy Technique Data Structures --- */
typedef struct {
    char food_id[15];
    char name[100];
    double weight;          /* Available weight in kg */
    double urgency_score;   /* Calculated from expiry countdown */
    double value;           /* Impact / Nutrition value */
    double ratio;           /* Value / Weight ratio */
    double taken_weight;    /* Weight allocated by greedy strategy */
    double taken_fraction;  /* Fraction (0.0 to 1.0) */
} GreedyItemResult;

typedef struct {
    double vehicle_capacity;
    double total_weight_loaded;
    double total_value_achieved;
    int items_count;
    GreedyItemResult items[MAX_ALGO_ITEMS];
    char steps_log[MAX_STEPS_LOG];
} GreedyAllocationResult;

/* --- 2. Dynamic Programming (0/1 Knapsack) Data Structures --- */
typedef struct {
    char food_id[15];
    char name[100];
    int weight;             /* Discrete parcel weight in kg (integer for DP table) */
    int value;              /* Community relief value score */
    int is_selected;        /* 1 if chosen in optimal subset, 0 otherwise */
} DPParcelItem;

typedef struct {
    int capacity;
    int num_items;
    int max_value;
    int total_weight_selected;
    int selected_indices[MAX_ALGO_ITEMS];
    int selected_count;
    DPParcelItem items[MAX_ALGO_ITEMS];
    /* DP Matrix sample for visualization (limited to max 20 items x 50 capacity columns for JSON) */
    int dp_table_rows;
    int dp_table_cols;
    int dp_table[25][55];
    char explanation[512];
} DPResult;

/* --- 3. Backtracking Problem Data Structures --- */
typedef struct {
    double target_weight;
    int total_items;
    int solution_found;     /* 1 if exact match exists, 0 otherwise */
    int nodes_explored;     /* Recursion tree states visited */
    int branches_pruned;    /* Branches cut off by bounding conditions */
    int selected_indices[MAX_ALGO_ITEMS];
    int selected_count;
    double achieved_sum;
    char steps_log[MAX_STEPS_LOG];
} BacktrackSubsetResult;

/* --- 4. Dijkstra Shortest Path Result --- */
typedef struct {
    char start_vertex[15];
    int num_vertices;
    char vertex_ids[MAX_VERTICES][15];
    char vertex_names[MAX_VERTICES][100];
    double min_distances[MAX_VERTICES];
    char paths[MAX_VERTICES][256];
} DijkstraResult;

/* --- 5. Sorting Benchmark Result --- */
typedef struct {
    int item_count;
    int merge_comparisons;
    int merge_swaps;
    int quick_comparisons;
    int quick_swaps;
    int insertion_comparisons;
    int insertion_swaps;
} SortBenchmarkResult;

/* --- 6. Comprehensive System Integrity Verification Report --- */
typedef struct {
    /* Linear Data Structures */
    int linked_list_ok;
    int stack_queue_ok;
    int expression_ok;
    double expression_test_val;

    /* Hierarchical & Graph Structures */
    int bst_ok;
    int traversals_ok;
    int graph_matrix_ok;
    int bfs_ok;
    int dfs_ok;

    /* Searching & Sorting */
    int linear_search_ok;
    int binary_search_ok;
    int sorting_ok;

    /* Optimization Solvers */
    int greedy_ok;
    int dp_ok;
    int backtracking_ok;

    int all_passed;
    char summary_message[1024];
} SystemIntegrityReport;

/* Backwards-compatibility alias */
typedef SystemIntegrityReport PhaseAuditReport;

/* --- Function Prototypes --- */

/* Greedy Food Allocation Optimization */
GreedyAllocationResult solve_greedy_vehicle_dispatch(FoodItem* items, int count, double vehicle_capacity);

/* Dijkstra Greedy Route Optimization */
DijkstraResult solve_dijkstra_routes(Graph* g, const char* start_id);

/* Dynamic Programming (0/1 Knapsack) Parcel Selection */
DPResult solve_dp_knapsack(FoodItem* items, int count, int batch_capacity);

/* Backtracking Exact Target Subset Sum */
BacktrackSubsetResult solve_backtrack_target_allocation(FoodItem* items, int count, double target_weight);

/* Backtracking Delivery Tour (TSP) */
void solve_backtracking_tour(Graph* g, char* out_tour_path, double* out_min_dist);

/* Extended Sorting & Performance Comparison */
SortBenchmarkResult run_sorting_benchmark(FoodItem* items, int count, DonorHashMap* donor_hash);
void quick_sort_food_instrumented(FoodItem* items, int low, int high, int sort_by_option, DonorHashMap* donor_hash, int* comps, int* swaps);
void insertion_sort_food_instrumented(FoodItem* items, int count, int sort_by_option, DonorHashMap* donor_hash, int* comps, int* swaps);

/* DFS Traversal */
void dfs_traverse_graph(Graph* g, const char* start_id, char* visit_order_out, int* visit_count);

/* Core System Verification */
SystemIntegrityReport run_system_verification(
    FoodItem* food_items, int food_count,
    DonorNode* donor_head, NGONode* ngo_head,
    Graph* route_graph
);

#define run_all_phases_verification run_system_verification

#endif /* ALGORITHMS_H */
