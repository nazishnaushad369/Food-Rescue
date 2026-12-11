#include "../include/server.h"
#include "../include/file_handler.h"
#include "../include/donor.h"
#include "../include/ngo.h"
#include "../include/food.h"
#include "../include/queue.h"
#include "../include/stack.h"
#include "../include/bst.h"
#include "../include/graph.h"
#include "../include/hashmap.h"
#include "../include/priority_queue.h"
#include "../include/algorithms.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

#define PORT 8080
#define BUFFER_SIZE 16384

/* --- Dedicated Visualizer Playground Structures & States in C Backend --- */

// 1. BST Viz Node
typedef struct VizBSTNode {
    int val;
    struct VizBSTNode* left;
    struct VizBSTNode* right;
} VizBSTNode;

static VizBSTNode* viz_bst_root = NULL;

static VizBSTNode* insert_viz_bst(VizBSTNode* root, int val) {
    if (root == NULL) {
        VizBSTNode* n = (VizBSTNode*)malloc(sizeof(VizBSTNode));
        n->val = val;
        n->left = n->right = NULL;
        return n;
    }
    if (val < root->val) {
        root->left = insert_viz_bst(root->left, val);
    } else {
        root->right = insert_viz_bst(root->right, val);
    }
    return root;
}

static VizBSTNode* min_viz_node(VizBSTNode* node) {
    VizBSTNode* curr = node;
    while (curr && curr->left != NULL) curr = curr->left;
    return curr;
}

static VizBSTNode* delete_viz_bst(VizBSTNode* root, int val) {
    if (root == NULL) return root;
    if (val < root->val) {
        root->left = delete_viz_bst(root->left, val);
    } else if (val > root->val) {
        root->right = delete_viz_bst(root->right, val);
    } else {
        if (root->left == NULL) {
            VizBSTNode* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            VizBSTNode* temp = root->left;
            free(root);
            return temp;
        }
        VizBSTNode* temp = min_viz_node(root->right);
        root->val = temp->val;
        root->right = delete_viz_bst(root->right, temp->val);
    }
    return root;
}

static void serialize_viz_bst(VizBSTNode* root, char* buf) {
    if (root == NULL) {
        strcat(buf, "null");
        return;
    }
    char node_buf[128];
    sprintf(node_buf, "{\"val\":%d,\"left\":", root->val);
    strcat(buf, node_buf);
    serialize_viz_bst(root->left, buf);
    strcat(buf, ",\"right\":");
    serialize_viz_bst(root->right, buf);
    strcat(buf, "}");
}

static void free_viz_bst(VizBSTNode* root) {
    if (root == NULL) return;
    free_viz_bst(root->left);
    free_viz_bst(root->right);
    free(root);
}

// 2. Heap Viz array
static int viz_heap[100] = {5, 12, 10, 24, 36, 15};
static int viz_heap_size = 6;

static void insert_viz_heap(int val) {
    if (viz_heap_size >= 100) return;
    viz_heap[viz_heap_size] = val;
    int idx = viz_heap_size;
    viz_heap_size++;
    while (idx > 0) {
        int parent = (idx - 1) / 2;
        if (viz_heap[idx] < viz_heap[parent]) {
            int temp = viz_heap[idx];
            viz_heap[idx] = viz_heap[parent];
            viz_heap[parent] = temp;
            idx = parent;
        } else {
            break;
        }
    }
}

static int extract_min_viz_heap() {
    if (viz_heap_size == 0) return -1;
    int root_val = viz_heap[0];
    viz_heap[0] = viz_heap[viz_heap_size - 1];
    viz_heap_size--;
    int idx = 0;
    while (1) {
        int left = 2 * idx + 1;
        int right = 2 * idx + 2;
        int smallest = idx;
        if (left < viz_heap_size && viz_heap[left] < viz_heap[smallest]) smallest = left;
        if (right < viz_heap_size && viz_heap[right] < viz_heap[smallest]) smallest = right;
        if (smallest != idx) {
            int temp = viz_heap[idx];
            viz_heap[idx] = viz_heap[smallest];
            viz_heap[smallest] = temp;
            idx = smallest;
        } else {
            break;
        }
    }
    return root_val;
}

// 3. Linked List Viz data
static char viz_ll[100][50] = {"D101", "D102", "D103"};
static int viz_ll_size = 3;

// 4. Queue Viz data
static char viz_q[100][50] = {"REQ1", "REQ2", "REQ3"};
static int viz_q_size = 3;

// 5. Stack Viz data
static char viz_s[100][50] = {"TX1", "TX2", "TX3"};
static int viz_s_size = 3;


/* String JSON extraction parser helper */
static void parse_json_string(const char* json, const char* key, char* output, int max_len) {
    char search_key[128];
    sprintf(search_key, "\"%s\":", key);
    char* pos = strstr(json, search_key);
    if (!pos) {
        sprintf(search_key, "%s:", key);
        pos = strstr(json, search_key);
    }
    if (pos) {
        pos += strlen(search_key);
        while (*pos == ' ' || *pos == '\t' || *pos == '\"') pos++;
        int idx = 0;
        while (*pos && *pos != '\"' && *pos != ',' && *pos != '}' && *pos != '\r' && *pos != '\n') {
            if (idx < max_len - 1) {
                output[idx++] = *pos;
            }
            pos++;
        }
        output[idx] = '\0';
    } else {
        output[0] = '\0';
    }
}

static double parse_json_double(const char* json, const char* key) {
    char val[64];
    parse_json_string(json, key, val, sizeof(val));
    return atof(val);
}

static int parse_json_int(const char* json, const char* key) {
    char val[64];
    parse_json_string(json, key, val, sizeof(val));
    return atoi(val);
}

/* Helper to send HTTP JSON responses with CORS headers reliably across Windows TCP */
static void send_json_response(SOCKET client_socket, const char* json_content) {
    int content_len = (int)strlen(json_content);
    char* response = (char*)malloc(content_len + 1024);
    if (response == NULL) return;
    int total_len = sprintf(response,
            "HTTP/1.1 200 OK\r\n"
            "Access-Control-Allow-Origin: *\r\n"
            "Access-Control-Allow-Methods: GET, POST, OPTIONS, DELETE\r\n"
            "Access-Control-Allow-Headers: Content-Type\r\n"
            "Content-Type: application/json\r\n"
            "Content-Length: %d\r\n"
            "Connection: close\r\n\r\n"
            "%s",
            content_len, json_content);
    
    int total_sent = 0;
    while (total_sent < total_len) {
        int bytes = send(client_socket, response + total_sent, total_len - total_sent, 0);
        if (bytes <= 0) break;
        total_sent += bytes;
    }
    free(response);
    shutdown(client_socket, SD_SEND);
}

/* Helper to send CORS preflight responses */
static void send_cors_preflight(SOCKET client_socket) {
    const char* response = 
        "HTTP/1.1 200 OK\r\n"
        "Access-Control-Allow-Origin: *\r\n"
        "Access-Control-Allow-Methods: GET, POST, OPTIONS, DELETE\r\n"
        "Access-Control-Allow-Headers: Content-Type\r\n"
        "Content-Length: 0\r\n"
        "Connection: close\r\n\r\n";
    send(client_socket, response, (int)strlen(response), 0);
    shutdown(client_socket, SD_SEND);
}

/* Starts HTTP server and loops socket listener */
void start_http_server(
    DonorNode** donor_head, DonorHashMap* donor_hash,
    NGONode** ngo_head, NGOHashMap* ngo_hash,
    FoodItem** food_items, int* food_count, PriorityQueue* food_pq,
    RequestQueue* req_queue, TransactionStack* tx_stack,
    BSTNode** bst_root, Graph* route_graph
) {
    WSADATA wsa;
    SOCKET server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int client_addr_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];

    // Seed visualizer BST with initial node
    viz_bst_root = insert_viz_bst(viz_bst_root, 12);
    viz_bst_root = insert_viz_bst(viz_bst_root, 6);
    viz_bst_root = insert_viz_bst(viz_bst_root, 18);
    viz_bst_root = insert_viz_bst(viz_bst_root, 4);
    viz_bst_root = insert_viz_bst(viz_bst_root, 10);
    viz_bst_root = insert_viz_bst(viz_bst_root, 24);

    printf("[*] Initializing Winsock...\n");
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("[-] Winsock Init Failed. Error Code: %d\n", WSAGetLastError());
        return;
    }

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == INVALID_SOCKET) {
        printf("[-] Socket creation failed. Error Code: %d\n", WSAGetLastError());
        WSACleanup();
        return;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        printf("[-] Bind Failed. Error Code: %d\n", WSAGetLastError());
        closesocket(server_socket);
        WSACleanup();
        return;
    }

    listen(server_socket, 3);
    printf("\n=======================================================\n");
    printf("[SUCCESS] C HTTP REST API Server listening on PORT %d\n", PORT);
    printf("Please keep this terminal window open and open frontend/index.html in browser.\n");
    printf("Press Ctrl+C inside this window to terminate server mode.\n");
    printf("=======================================================\n");

    while ((client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &client_addr_len)) != INVALID_SOCKET) {
        memset(buffer, 0, sizeof(buffer));
        int bytes_received = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
        if (bytes_received <= 0) {
            closesocket(client_socket);
            continue;
        }

        char method[16] = {0}, path[256] = {0}, protocol[16] = {0};
        sscanf(buffer, "%s %s %s", method, path, protocol);

        // Preflight CORS handle
        if (strcmp(method, "OPTIONS") == 0) {
            send_cors_preflight(client_socket);
            closesocket(client_socket);
            continue;
        }

        char* body = strstr(buffer, "\r\n\r\n");
        if (body) body += 4;

        /* --- API Routing System --- */

        // POST /api/login
        if (strcmp(path, "/api/login") == 0 && strcmp(method, "POST") == 0 && body) {
            char username[50] = {0};
            char password[50] = {0};
            parse_json_string(body, "username", username, sizeof(username));
            parse_json_string(body, "password", password, sizeof(password));

            if (strcmp(username, "admin") == 0 && strcmp(password, "admin123") == 0) {
                send_json_response(client_socket, "{\"status\":\"success\",\"role\":\"admin\",\"id\":\"ADMIN\",\"name\":\"Project Evaluator\"}");
            } else {
                int found = 0;
                DonorNode* curr_donor = *donor_head;
                while (curr_donor != NULL) {
                    if (strcmp(curr_donor->data.username, username) == 0 && strcmp(curr_donor->data.password, password) == 0) {
                        char res[512];
                        sprintf(res, "{\"status\":\"success\",\"role\":\"donor\",\"id\":\"%s\",\"name\":\"%s\"}", 
                                curr_donor->data.id, curr_donor->data.name);
                        send_json_response(client_socket, res);
                        found = 1;
                        break;
                    }
                    curr_donor = curr_donor->next;
                }
                
                if (!found) {
                    NGONode* curr_ngo = *ngo_head;
                    while (curr_ngo != NULL) {
                        if (strcmp(curr_ngo->data.username, username) == 0 && strcmp(curr_ngo->data.password, password) == 0) {
                            char res[512];
                            sprintf(res, "{\"status\":\"success\",\"role\":\"ngo\",\"id\":\"%s\",\"name\":\"%s\"}", 
                                    curr_ngo->data.id, curr_ngo->data.name);
                            send_json_response(client_socket, res);
                            found = 1;
                            break;
                        }
                        curr_ngo = curr_ngo->next;
                    }
                }
                
                if (!found) {
                    send_json_response(client_socket, "{\"status\":\"failed\",\"message\":\"Invalid username or password\"}");
                }
            }
        }
        // POST /api/register
        else if (strcmp(path, "/api/register") == 0 && strcmp(method, "POST") == 0 && body) {
            char name[100] = {0};
            char contact[20] = {0};
            char address[200] = {0};
            char username[50] = {0};
            char password[50] = {0};
            char role[20] = {0};
            
            parse_json_string(body, "name", name, sizeof(name));
            parse_json_string(body, "contact", contact, sizeof(contact));
            parse_json_string(body, "address", address, sizeof(address));
            parse_json_string(body, "username", username, sizeof(username));
            parse_json_string(body, "password", password, sizeof(password));
            parse_json_string(body, "role", role, sizeof(role));

            int taken = 0;
            if (strcmp(username, "admin") == 0) taken = 1;
            
            DonorNode* curr_d = *donor_head;
            while (curr_d != NULL) {
                if (strcmp(curr_d->data.username, username) == 0) { taken = 1; break; }
                curr_d = curr_d->next;
            }
            if (!taken) {
                NGONode* curr_n = *ngo_head;
                while (curr_n != NULL) {
                    if (strcmp(curr_n->data.username, username) == 0) { taken = 1; break; }
                    curr_n = curr_n->next;
                }
            }

            if (taken) {
                send_json_response(client_socket, "{\"status\":\"failed\",\"message\":\"Username is already taken\"}");
            } else {
                char generated_id[15];
                if (strcmp(role, "donor") == 0) {
                    Donor d;
                    int max_num = 100;
                    DonorNode* curr = *donor_head;
                    while (curr != NULL) {
                        int num;
                        if (sscanf(curr->data.id, "D%d", &num) == 1 && num > max_num) max_num = num;
                        curr = curr->next;
                    }
                    sprintf(d.id, "D%d", max_num + 1);
                    strcpy(generated_id, d.id);
                    
                    strcpy(d.name, name);
                    strcpy(d.contact, contact);
                    strcpy(d.address, address);
                    strcpy(d.username, username);
                    strcpy(d.password, password);

                    insert_donor(donor_head, d);
                    if (*donor_head != NULL) {
                        insert_donor_hashmap(donor_hash, *donor_head);
                    }
                    save_donors(*donor_head);
                    
                    // Add vertex in routing graph and link to central hub (distance: 10.0 + random)
                    add_vertex(route_graph, d.id, d.name, "DONOR");
                    double distance = 5.0 + (rand() % 200) / 10.0;
                    add_edge(route_graph, "H101", d.id, distance);
                    
                    printf("[API Server] Registered Donor: %s (%s) and linked to central hub graph\n", d.id, d.name);
                } else {
                    NGO ngo;
                    int max_num = 100;
                    NGONode* curr = *ngo_head;
                    while (curr != NULL) {
                        int num;
                        if (sscanf(curr->data.id, "R%d", &num) == 1 && num > max_num) max_num = num;
                        curr = curr->next;
                    }
                    sprintf(ngo.id, "R%d", max_num + 1);
                    strcpy(generated_id, ngo.id);
                    
                    strcpy(ngo.name, name);
                    strcpy(ngo.contact, contact);
                    strcpy(ngo.address, address);
                    strcpy(ngo.username, username);
                    strcpy(ngo.password, password);

                    insert_ngo(ngo_head, ngo);
                    if (*ngo_head != NULL) {
                        insert_ngo_hashmap(ngo_hash, *ngo_head);
                    }
                    save_ngos(*ngo_head);
                    
                    // Add vertex in routing graph and link to central hub
                    add_vertex(route_graph, ngo.id, ngo.name, "NGO");
                    double distance = 5.0 + (rand() % 200) / 10.0;
                    add_edge(route_graph, "H101", ngo.id, distance);
                    
                    printf("[API Server] Registered NGO: %s (%s) and linked to central hub graph\n", ngo.id, ngo.name);
                }

                char res[256];
                sprintf(res, "{\"status\":\"success\",\"id\":\"%s\",\"role\":\"%s\"}", generated_id, role);
                send_json_response(client_socket, res);
            }
        }
        
        // GET /api/donors
        else if (strcmp(path, "/api/donors") == 0 && strcmp(method, "GET") == 0) {
            char json[BUFFER_SIZE] = "[";
            DonorNode* curr = *donor_head;
            while (curr != NULL) {
                char item[512];
                sprintf(item, "{\"id\":\"%s\",\"name\":\"%s\",\"contact\":\"%s\",\"address\":\"%s\"}",
                        curr->data.id, curr->data.name, curr->data.contact, curr->data.address);
                strcat(json, item);
                if (curr->next) strcat(json, ",");
                curr = curr->next;
            }
            strcat(json, "]");
            send_json_response(client_socket, json);
        }
        // POST /api/donors (Create)
        else if (strcmp(path, "/api/donors") == 0 && strcmp(method, "POST") == 0 && body) {
            Donor d;
            int max_num = 100;
            DonorNode* curr = *donor_head;
            while (curr != NULL) {
                int num;
                if (sscanf(curr->data.id, "D%d", &num) == 1 && num > max_num) max_num = num;
                curr = curr->next;
            }
            sprintf(d.id, "D%d", max_num + 1);

            parse_json_string(body, "name", d.name, sizeof(d.name));
            parse_json_string(body, "contact", d.contact, sizeof(d.contact));
            parse_json_string(body, "address", d.address, sizeof(d.address));

            insert_donor(donor_head, d);
            if (*donor_head != NULL) {
                insert_donor_hashmap(donor_hash, *donor_head);
            }
            save_donors(*donor_head);
            printf("[API Server] Registered Donor: %s (%s)\n", d.id, d.name);

            char res[256];
            sprintf(res, "{\"status\":\"success\",\"id\":\"%s\"}", d.id);
            send_json_response(client_socket, res);
        }
        // POST /api/donors/update
        else if (strcmp(path, "/api/donors/update") == 0 && strcmp(method, "POST") == 0 && body) {
            char id[15], name[100], contact[20], address[200];
            parse_json_string(body, "id", id, sizeof(id));
            parse_json_string(body, "name", name, sizeof(name));
            parse_json_string(body, "contact", contact, sizeof(contact));
            parse_json_string(body, "address", address, sizeof(address));

            update_donor(*donor_head, id, name, contact, address);
            save_donors(*donor_head);
            printf("[API Server] Updated Donor: %s\n", id);

            send_json_response(client_socket, "{\"status\":\"success\"}");
        }
        // POST /api/donors/delete (Delete)
        else if (strcmp(path, "/api/donors/delete") == 0 && strcmp(method, "POST") == 0 && body) {
            char id[15];
            parse_json_string(body, "id", id, sizeof(id));
            int success = delete_donor(donor_head, id);
            delete_donor_hashmap(donor_hash, id);
            save_donors(*donor_head);
            printf("[API Server] Unregistered Donor: %s (Status: %s)\n", id, success ? "SUCCESS" : "NOT FOUND");

            char res[256];
            sprintf(res, "{\"status\":\"%s\"}", success ? "success" : "failed");
            send_json_response(client_socket, res);
        }
        // POST /api/donors/search (Linear Search in C)
        else if (strcmp(path, "/api/donors/search") == 0 && strcmp(method, "POST") == 0 && body) {
            char query[100];
            parse_json_string(body, "query", query, sizeof(query));

            int comparisons = 0;
            DonorNode* curr = *donor_head;
            char json[BUFFER_SIZE] = "[";
            while (curr != NULL) {
                comparisons++;
                if (strstr(curr->data.name, query) != NULL || strcmp(curr->data.id, query) == 0) {
                    char item[512];
                    sprintf(item, "{\"id\":\"%s\",\"name\":\"%s\",\"contact\":\"%s\",\"address\":\"%s\"}",
                            curr->data.id, curr->data.name, curr->data.contact, curr->data.address);
                    strcat(json, item);
                    strcat(json, ",");
                }
                curr = curr->next;
            }
            // Remove trailing comma if exists
            int len = strlen(json);
            if (json[len - 1] == ',') json[len - 1] = '\0';
            strcat(json, "]");

            char response_json[BUFFER_SIZE + 256];
            sprintf(response_json, "{\"comparisons\":%d,\"results\":%s}", comparisons, json);
            send_json_response(client_socket, response_json);
        }

        // GET /api/ngos
        else if (strcmp(path, "/api/ngos") == 0 && strcmp(method, "GET") == 0) {
            char json[BUFFER_SIZE] = "[";
            NGONode* curr = *ngo_head;
            while (curr != NULL) {
                char item[512];
                sprintf(item, "{\"id\":\"%s\",\"name\":\"%s\",\"contact\":\"%s\",\"address\":\"%s\"}",
                        curr->data.id, curr->data.name, curr->data.contact, curr->data.address);
                strcat(json, item);
                if (curr->next) strcat(json, ",");
                curr = curr->next;
            }
            strcat(json, "]");
            send_json_response(client_socket, json);
        }
        // POST /api/ngos (Create)
        else if (strcmp(path, "/api/ngos") == 0 && strcmp(method, "POST") == 0 && body) {
            NGO ngo;
            int max_num = 100;
            NGONode* curr = *ngo_head;
            while (curr != NULL) {
                int num;
                if (sscanf(curr->data.id, "R%d", &num) == 1 && num > max_num) max_num = num;
                curr = curr->next;
            }
            sprintf(ngo.id, "R%d", max_num + 1);

            parse_json_string(body, "name", ngo.name, sizeof(ngo.name));
            parse_json_string(body, "contact", ngo.contact, sizeof(ngo.contact));
            parse_json_string(body, "address", ngo.address, sizeof(ngo.address));

            insert_ngo(ngo_head, ngo);
            if (*ngo_head != NULL) {
                insert_ngo_hashmap(ngo_hash, *ngo_head);
            }
            save_ngos(*ngo_head);
            printf("[API Server] Registered NGO: %s (%s)\n", ngo.id, ngo.name);

            char res[256];
            sprintf(res, "{\"status\":\"success\",\"id\":\"%s\"}", ngo.id);
            send_json_response(client_socket, res);
        }
        // POST /api/ngos/update
        else if (strcmp(path, "/api/ngos/update") == 0 && strcmp(method, "POST") == 0 && body) {
            char id[15], name[100], contact[20], address[200];
            parse_json_string(body, "id", id, sizeof(id));
            parse_json_string(body, "name", name, sizeof(name));
            parse_json_string(body, "contact", contact, sizeof(contact));
            parse_json_string(body, "address", address, sizeof(address));

            update_ngo(*ngo_head, id, name, contact, address);
            save_ngos(*ngo_head);
            printf("[API Server] Updated NGO: %s\n", id);

            send_json_response(client_socket, "{\"status\":\"success\"}");
        }
        // POST /api/ngos/delete (Delete)
        else if (strcmp(path, "/api/ngos/delete") == 0 && strcmp(method, "POST") == 0 && body) {
            char id[15];
            parse_json_string(body, "id", id, sizeof(id));
            int success = delete_ngo(ngo_head, id);
            delete_ngo_hashmap(ngo_hash, id);
            save_ngos(*ngo_head);
            printf("[API Server] Unregistered NGO: %s (Status: %s)\n", id, success ? "SUCCESS" : "NOT FOUND");

            char res[256];
            sprintf(res, "{\"status\":\"%s\"}", success ? "success" : "failed");
            send_json_response(client_socket, res);
        }
        // POST /api/ngos/search (Linear Search in C)
        else if (strcmp(path, "/api/ngos/search") == 0 && strcmp(method, "POST") == 0 && body) {
            char query[100];
            parse_json_string(body, "query", query, sizeof(query));

            int comparisons = 0;
            NGONode* curr = *ngo_head;
            char json[BUFFER_SIZE] = "[";
            while (curr != NULL) {
                comparisons++;
                if (strstr(curr->data.name, query) != NULL || strcmp(curr->data.id, query) == 0) {
                    char item[512];
                    sprintf(item, "{\"id\":\"%s\",\"name\":\"%s\",\"contact\":\"%s\",\"address\":\"%s\"}",
                            curr->data.id, curr->data.name, curr->data.contact, curr->data.address);
                    strcat(json, item);
                    strcat(json, ",");
                }
                curr = curr->next;
            }
            int len = strlen(json);
            if (json[len - 1] == ',') json[len - 1] = '\0';
            strcat(json, "]");

            char response_json[BUFFER_SIZE + 256];
            sprintf(response_json, "{\"comparisons\":%d,\"results\":%s}", comparisons, json);
            send_json_response(client_socket, response_json);
        }

        // GET /api/food
        else if (strcmp(path, "/api/food") == 0 && strcmp(method, "GET") == 0) {
            char json[BUFFER_SIZE] = "[";
            for (int i = 0; i < *food_count; i++) {
                FoodItem it = (*food_items)[i];
                char item[512];
                sprintf(item, "{\"id\":\"%s\",\"donor_id\":\"%s\",\"name\":\"%s\",\"type\":\"%s\",\"quantity\":%.2f,\"expiry\":%d,\"status\":\"%s\"}",
                        it.id, it.donor_id, it.name, it.type, it.quantity, it.expiry.hour, it.status);
                strcat(json, item);
                if (i < *food_count - 1) strcat(json, ",");
            }
            strcat(json, "]");
            send_json_response(client_socket, json);
        }
        // POST /api/food (Create)
        else if (strcmp(path, "/api/food") == 0 && strcmp(method, "POST") == 0 && body) {
            FoodItem it;
            int max_num = 100;
            for (int i = 0; i < *food_count; i++) {
                int num;
                if (sscanf((*food_items)[i].id, "F%d", &num) == 1 && num > max_num) max_num = num;
            }
            sprintf(it.id, "F%d", max_num + 1);

            parse_json_string(body, "donor_id", it.donor_id, sizeof(it.donor_id));
            parse_json_string(body, "name", it.name, sizeof(it.name));
            parse_json_string(body, "type", it.type, sizeof(it.type));
            it.quantity = parse_json_double(body, "quantity");
            int exp_hrs = parse_json_int(body, "expiry");
            
            Date now = {2026, 8, 20, 10, 30};
            now.hour += exp_hrs;
            while (now.hour >= 24) {
                now.hour -= 24;
                now.day += 1;
            }
            it.expiry = now;
            strcpy(it.status, "AVAILABLE");

            (*food_count)++;
            *food_items = realloc(*food_items, (*food_count) * sizeof(FoodItem));
            (*food_items)[(*food_count) - 1] = it;

            // Insert into Min Heap & BST
            insert_pq(food_pq, it);
            *bst_root = insert_bst(*bst_root, it);

            save_food(*food_items, *food_count);
            printf("[API Server] Registered Food Donation: %s (%s)\n", it.id, it.name);

            char res[256];
            sprintf(res, "{\"status\":\"success\",\"id\":\"%s\"}", it.id);
            send_json_response(client_socket, res);
        }
        // POST /api/food/delete (Physical Delete from inventory, rebuilding Min Heap & BST)
        else if (strcmp(path, "/api/food/delete") == 0 && strcmp(method, "POST") == 0 && body) {
            char id[15];
            parse_json_string(body, "id", id, sizeof(id));
            
            int found_idx = -1;
            for (int i = 0; i < *food_count; i++) {
                if (strcmp((*food_items)[i].id, id) == 0) {
                    found_idx = i;
                    break;
                }
            }

            if (found_idx != -1) {
                Date expiry = (*food_items)[found_idx].expiry;
                
                // Shift elements in array
                for (int i = found_idx; i < *food_count - 1; i++) {
                    (*food_items)[i] = (*food_items)[i+1];
                }
                (*food_count)--;
                
                // Rebuild Min Heap
                free_pq(food_pq);
                *food_pq = *create_pq(*food_count + 10);
                for (int i = 0; i < *food_count; i++) {
                    if (strcmp((*food_items)[i].status, "AVAILABLE") == 0) {
                        insert_pq(food_pq, (*food_items)[i]);
                    }
                }

                // Delete from BST
                *bst_root = delete_bst(*bst_root, expiry, id);

                save_food(*food_items, *food_count);
                printf("[API Server] Deleted Food Item: %s\n", id);
                send_json_response(client_socket, "{\"status\":\"success\"}");
            } else {
                send_json_response(client_socket, "{\"status\":\"failed\",\"message\":\"food not found\"}");
            }
        }
        // POST /api/food/sort (Merge Sort in C)
        else if (strcmp(path, "/api/food/sort") == 0 && strcmp(method, "POST") == 0 && body) {
            char sort_by[30];
            parse_json_string(body, "sort_by", sort_by, sizeof(sort_by));
            int opt = SORT_BY_EXPIRY;
            if (strcmp(sort_by, "quantity") == 0) opt = SORT_BY_QUANTITY;
            else if (strcmp(sort_by, "donor") == 0) opt = SORT_BY_DONOR_NAME;

            printf("[API Server] Running C Merge Sort by key: %s\n", sort_by);
            merge_sort_food(*food_items, 0, *food_count - 1, opt, donor_hash);

            // Return sorted inventory
            char json[BUFFER_SIZE] = "[";
            for (int i = 0; i < *food_count; i++) {
                FoodItem it = (*food_items)[i];
                char item[512];
                sprintf(item, "{\"id\":\"%s\",\"donor_id\":\"%s\",\"name\":\"%s\",\"type\":\"%s\",\"quantity\":%.2f,\"expiry\":%d,\"status\":\"%s\"}",
                        it.id, it.donor_id, it.name, it.type, it.quantity, it.expiry.hour, it.status);
                strcat(json, item);
                if (i < *food_count - 1) strcat(json, ",");
            }
            strcat(json, "]");
            send_json_response(client_socket, json);
        }
        // POST /api/food/search (Binary Search in C on Food ID)
        else if (strcmp(path, "/api/food/search") == 0 && strcmp(method, "POST") == 0 && body) {
            char target_id[15];
            parse_json_string(body, "id", target_id, sizeof(target_id));

            // Binary Search requires array to be sorted by ID first
            FoodItem* temp_arr = malloc((*food_count) * sizeof(FoodItem));
            memcpy(temp_arr, *food_items, (*food_count) * sizeof(FoodItem));
            
            // Simple selection/bubble sort by ID to ensure sorted state
            for (int i = 0; i < *food_count - 1; i++) {
                for (int j = i + 1; j < *food_count; j++) {
                    if (strcmp(temp_arr[i].id, temp_arr[j].id) > 0) {
                        FoodItem temp = temp_arr[i];
                        temp_arr[i] = temp_arr[j];
                        temp_arr[j] = temp;
                    }
                }
            }

            int steps = 0;
            int found_idx = binary_search_food(temp_arr, *food_count, target_id, &steps);

            char res[512];
            if (found_idx != -1) {
                FoodItem it = temp_arr[found_idx];
                sprintf(res, "{\"found\":true,\"comparisons\":%d,\"id\":\"%s\",\"name\":\"%s\",\"type\":\"%s\",\"quantity\":%.2f,\"expiry\":%d,\"status\":\"%s\"}",
                        steps, it.id, it.name, it.type, it.quantity, it.expiry.hour, it.status);
            } else {
                sprintf(res, "{\"found\":false,\"comparisons\":%d}", steps);
            }
            free(temp_arr);
            send_json_response(client_socket, res);
        }

        // GET /api/requests
        else if (strcmp(path, "/api/requests") == 0 && strcmp(method, "GET") == 0) {
            char json[BUFFER_SIZE] = "[";
            RequestNode* curr = req_queue->front;
            while (curr != NULL) {
                char item[512];
                sprintf(item, "{\"request_id\":\"%s\",\"ngo_id\":\"%s\",\"preferred_type\":\"%s\",\"quantity_needed\":%.2f}",
                        curr->data.request_id, curr->data.ngo_id, curr->data.preferred_type, curr->data.quantity_needed);
                strcat(json, item);
                if (curr->next) strcat(json, ",");
                curr = curr->next;
            }
            strcat(json, "]");
            send_json_response(client_socket, json);
        }
        // POST /api/requests
        else if (strcmp(path, "/api/requests") == 0 && strcmp(method, "POST") == 0 && body) {
            DonationRequest req;
            int max_num = 100;
            RequestNode* curr = req_queue->front;
            while (curr != NULL) {
                int num;
                if (sscanf(curr->data.request_id, "REQ%d", &num) == 1 && num > max_num) max_num = num;
                curr = curr->next;
            }
            sprintf(req.request_id, "REQ%d", max_num + 1);

            parse_json_string(body, "ngo_id", req.ngo_id, sizeof(req.ngo_id));
            parse_json_string(body, "preferred_type", req.preferred_type, sizeof(req.preferred_type));
            req.quantity_needed = parse_json_double(body, "quantity_needed");
            req.request_date = (Date){2026, 8, 20, 10, 30};

            enqueue(req_queue, req);
            save_requests(req_queue);
            printf("[API Server] NGO Request Enqueued: %s\n", req.request_id);

            char res[256];
            sprintf(res, "{\"status\":\"success\",\"id\":\"%s\"}", req.request_id);
            send_json_response(client_socket, res);
        }

        // POST /api/allocate (runs Step Match in C backend!)
        else if (strcmp(path, "/api/allocate") == 0 && strcmp(method, "POST") == 0) {
            printf("[API Server] Running step allocation matching engine...\n");
            allocate_food(req_queue, food_pq, tx_stack, *food_items, food_count, donor_hash, ngo_hash);
            
            // Rebuild BST from current available food items
            free_bst(*bst_root);
            *bst_root = NULL;
            for (int i = 0; i < *food_count; i++) {
                if (strcmp((*food_items)[i].status, "AVAILABLE") == 0) {
                    *bst_root = insert_bst(*bst_root, (*food_items)[i]);
                }
            }

            char res[256];
            sprintf(res, "{\"status\":\"success\",\"queue_size\":%d,\"heap_size\":%d}", req_queue->size, food_pq->size);
            send_json_response(client_socket, res);
        }

        // GET /api/transactions
        else if (strcmp(path, "/api/transactions") == 0 && strcmp(method, "GET") == 0) {
            char json[BUFFER_SIZE] = "[";
            TransactionNode* curr = tx_stack->top;
            while (curr != NULL) {
                char item[512];
                sprintf(item, "{\"transaction_id\":\"%s\",\"food_id\":\"%s\",\"donor_id\":\"%s\",\"ngo_id\":\"%s\",\"quantity_allocated\":%.2f}",
                        curr->data.transaction_id, curr->data.food_id, curr->data.donor_id, curr->data.ngo_id, curr->data.quantity_allocated);
                strcat(json, item);
                if (curr->next) strcat(json, ",");
                curr = curr->next;
            }
            strcat(json, "]");
            send_json_response(client_socket, json);
        }

        // GET /api/graph
        else if (strcmp(path, "/api/graph") == 0 && strcmp(method, "GET") == 0) {
            char json[BUFFER_SIZE] = "{\"vertices\":[";
            for (int i = 0; i < route_graph->num_vertices; i++) {
                char v[256];
                sprintf(v, "{\"id\":\"%s\",\"name\":\"%s\",\"type\":\"%s\"}",
                        route_graph->vertices[i].id, route_graph->vertices[i].name, route_graph->vertices[i].type);
                strcat(json, v);
                if (i < route_graph->num_vertices - 1) strcat(json, ",");
            }
            strcat(json, "],\"matrix\":[");
            for (int i = 0; i < route_graph->num_vertices; i++) {
                strcat(json, "[");
                for (int j = 0; j < route_graph->num_vertices; j++) {
                    char w[32];
                    sprintf(w, "%.1f", route_graph->adj_matrix[i][j]);
                    strcat(json, w);
                    if (j < route_graph->num_vertices - 1) strcat(json, ",");
                }
                strcat(json, "]");
                if (i < route_graph->num_vertices - 1) strcat(json, ",");
            }
            strcat(json, "]}");
            send_json_response(client_socket, json);
        }
        // POST /api/graph/edge (Add Edge in C graph)
        else if (strcmp(path, "/api/graph/edge") == 0 && strcmp(method, "POST") == 0 && body) {
            char from[15], to[15];
            double weight = parse_json_double(body, "weight");
            parse_json_string(body, "from", from, sizeof(from));
            parse_json_string(body, "to", to, sizeof(to));

            add_edge(route_graph, from, to, weight);
            printf("[API Server] Added routing link in graph: %s - %s (%.1f km)\n", from, to, weight);
            send_json_response(client_socket, "{\"status\":\"success\"}");
        }
        // POST /api/graph/edge/delete
        else if (strcmp(path, "/api/graph/edge/delete") == 0 && strcmp(method, "POST") == 0 && body) {
            char from[15], to[15];
            parse_json_string(body, "from", from, sizeof(from));
            parse_json_string(body, "to", to, sizeof(to));

            int u = find_vertex_index(route_graph, from);
            int v = find_vertex_index(route_graph, to);
            if (u != -1 && v != -1) {
                route_graph->adj_matrix[u][v] = 0.0;
                route_graph->adj_matrix[v][u] = 0.0;
            }
            printf("[API Server] Removed routing link: %s - %s\n", from, to);
            send_json_response(client_socket, "{\"status\":\"success\"}");
        }
        // POST /api/graph/bfs (Run C BFS)
        else if (strcmp(path, "/api/graph/bfs") == 0 && strcmp(method, "POST") == 0 && body) {
            char start_id[15];
            parse_json_string(body, "start_id", start_id, sizeof(start_id));

            int start = find_vertex_index(route_graph, start_id);
            if (start == -1) {
                send_json_response(client_socket, "{\"status\":\"failed\",\"message\":\"start node not found\"}");
                closesocket(client_socket);
                continue;
            }

            // Run BFS matching vertices
            int visited[MAX_VERTICES] = {0};
            int queue[MAX_VERTICES];
            int parent[MAX_VERTICES];
            double distance[MAX_VERTICES];
            int front = 0, rear = 0;

            for (int i = 0; i < route_graph->num_vertices; i++) {
                parent[i] = -1;
                distance[i] = 0.0;
            }

            visited[start] = 1;
            queue[rear++] = start;

            char path_json[BUFFER_SIZE] = "[";
            while (front < rear) {
                int curr = queue[front++];
                char v_json[512];
                sprintf(v_json, "{\"id\":\"%s\",\"name\":\"%s\",\"type\":\"%s\",\"distance\":%.1f}",
                        route_graph->vertices[curr].id, route_graph->vertices[curr].name, route_graph->vertices[curr].type, distance[curr]);
                strcat(path_json, v_json);
                strcat(path_json, ",");

                for (int i = 0; i < route_graph->num_vertices; i++) {
                    if (route_graph->adj_matrix[curr][i] > 0.0 && !visited[i]) {
                        visited[i] = 1;
                        parent[i] = curr;
                        distance[i] = distance[curr] + route_graph->adj_matrix[curr][i];
                        queue[rear++] = i;
                    }
                }
            }
            int plen = strlen(path_json);
            if (path_json[plen - 1] == ',') path_json[plen - 1] = '\0';
            strcat(path_json, "]");

            send_json_response(client_socket, path_json);
        }

        // GET /api/hashmap/donors (Donor bucket chains display)
        else if (strcmp(path, "/api/hashmap/donors") == 0 && strcmp(method, "GET") == 0) {
            char json[BUFFER_SIZE] = "[";
            for (int i = 0; i < HASH_SIZE; i++) {
                char bucket[BUFFER_SIZE/10] = "[";
                DonorNode* curr = donor_hash->buckets[i];
                while (curr != NULL) {
                    char item[256];
                    sprintf(item, "\"%s\"", curr->data.id);
                    strcat(bucket, item);
                    if (curr->next) strcat(bucket, ",");
                    curr = curr->next;
                }
                strcat(bucket, "]");
                strcat(json, bucket);
                if (i < HASH_SIZE - 1) strcat(json, ",");
            }
            strcat(json, "]");
            send_json_response(client_socket, json);
        }

        // GET /api/hashmap/ngos (NGO bucket chains display)
        else if (strcmp(path, "/api/hashmap/ngos") == 0 && strcmp(method, "GET") == 0) {
            char json[BUFFER_SIZE] = "[";
            for (int i = 0; i < HASH_SIZE; i++) {
                char bucket[BUFFER_SIZE/10] = "[";
                NGONode* curr = ngo_hash->buckets[i];
                while (curr != NULL) {
                    char item[256];
                    sprintf(item, "\"%s\"", curr->data.id);
                    strcat(bucket, item);
                    if (curr->next) strcat(bucket, ",");
                    curr = curr->next;
                }
                strcat(bucket, "]");
                strcat(json, bucket);
                if (i < HASH_SIZE - 1) strcat(json, ",");
            }
            strcat(json, "]");
            send_json_response(client_socket, json);
        }

        // GET /api/heap (Raw priority queue display)
        else if (strcmp(path, "/api/heap") == 0 && strcmp(method, "GET") == 0) {
            char json[BUFFER_SIZE] = "[";
            for (int i = 0; i < food_pq->size; i++) {
                FoodItem it = food_pq->items[i];
                char item[256];
                sprintf(item, "{\"id\":\"%s\",\"expiry\":%d}", it.id, it.expiry.hour);
                strcat(json, item);
                if (i < food_pq->size - 1) strcat(json, ",");
            }
            strcat(json, "]");
            send_json_response(client_socket, json);
        }

        // GET /api/bst/traversal (Tree listings)
        else if (strcmp(path, "/api/bst/traversal") == 0 && strcmp(method, "GET") == 0) {
            // Helper to recursively traverse and append to json strings
            char json[BUFFER_SIZE] = "";
            serialize_viz_bst(viz_bst_root, json);
            send_json_response(client_socket, json);
        }

        /* --- ALGORITHMIC & VERIFICATION API ROUTES --- */

        // GET /api/bst/traversals (Inorder, Preorder, Postorder of real Food Inventory BST)
        else if (strcmp(path, "/api/bst/traversals") == 0 && strcmp(method, "GET") == 0) {
            FoodItem* in_arr = (FoodItem*)malloc((*food_count + 1) * sizeof(FoodItem));
            FoodItem* pre_arr = (FoodItem*)malloc((*food_count + 1) * sizeof(FoodItem));
            FoodItem* post_arr = (FoodItem*)malloc((*food_count + 1) * sizeof(FoodItem));

            int in_count = collect_bst_inorder(*bst_root, in_arr, *food_count, 0);
            int pre_count = collect_bst_preorder(*bst_root, pre_arr, *food_count, 0);
            int post_count = collect_bst_postorder(*bst_root, post_arr, *food_count, 0);

            char* json = (char*)malloc(32768);
            char buf[256];
            strcpy(json, "{\"inorder\":[");
            for (int i = 0; i < in_count; i++) {
                sprintf(buf, "{\"id\":\"%s\",\"name\":\"%s\",\"type\":\"%s\",\"expiry\":%d}",
                        in_arr[i].id, in_arr[i].name, in_arr[i].type, in_arr[i].expiry.hour);
                strcat(json, buf);
                if (i < in_count - 1) strcat(json, ",");
            }
            strcat(json, "],\"preorder\":[");
            for (int i = 0; i < pre_count; i++) {
                sprintf(buf, "{\"id\":\"%s\",\"name\":\"%s\",\"type\":\"%s\",\"expiry\":%d}",
                        pre_arr[i].id, pre_arr[i].name, pre_arr[i].type, pre_arr[i].expiry.hour);
                strcat(json, buf);
                if (i < pre_count - 1) strcat(json, ",");
            }
            strcat(json, "],\"postorder\":[");
            for (int i = 0; i < post_count; i++) {
                sprintf(buf, "{\"id\":\"%s\",\"name\":\"%s\",\"type\":\"%s\",\"expiry\":%d}",
                        post_arr[i].id, post_arr[i].name, post_arr[i].type, post_arr[i].expiry.hour);
                strcat(json, buf);
                if (i < post_count - 1) strcat(json, ",");
            }
            strcat(json, "]}");

            free(in_arr);
            free(pre_arr);
            free(post_arr);
            send_json_response(client_socket, json);
            free(json);
        }

        // POST /api/graph/dfs (Graph DFS Traversal)
        else if (strcmp(path, "/api/graph/dfs") == 0 && strcmp(method, "POST") == 0) {
            char start_id[15] = "H101";
            if (body) {
                parse_json_string(body, "start_id", start_id, sizeof(start_id));
                if (strlen(start_id) == 0) strcpy(start_id, "H101");
            }
            char visit_order[1024] = {0};
            int visit_count = 0;
            dfs_traverse_graph(route_graph, start_id, visit_order, &visit_count);
            char res[2048];
            sprintf(res, "{\"start_id\":\"%s\",\"visit_order\":\"%s\",\"visit_count\":%d}", start_id, visit_order, visit_count);
            send_json_response(client_socket, res);
        }

        // POST /api/food/sort-compare (Compare Merge, Quick, Insertion Sort)
        else if (strcmp(path, "/api/food/sort-compare") == 0 && strcmp(method, "POST") == 0) {
            SortBenchmarkResult res = run_sorting_benchmark(*food_items, *food_count, donor_hash);
            char json[1024];
            sprintf(json, "{\"item_count\":%d,\"merge\":{\"comparisons\":%d,\"swaps\":%d,\"complexity\":\"O(n log n)\"},\"quick\":{\"comparisons\":%d,\"swaps\":%d,\"complexity\":\"O(n log n) avg\"},\"insertion\":{\"comparisons\":%d,\"swaps\":%d,\"complexity\":\"O(n^2)\"}}",
                    res.item_count, res.merge_comparisons, res.merge_swaps, res.quick_comparisons, res.quick_swaps, res.insertion_comparisons, res.insertion_swaps);
            send_json_response(client_socket, json);
        }

        // POST or GET /api/stack/expression (Infix Stack Expression Handling)
        else if (strcmp(path, "/api/stack/expression") == 0 && (strcmp(method, "POST") == 0 || strcmp(method, "GET") == 0)) {
            char expression[128] = {0};
            double urgency = 8.0;
            double distance = 25.0;
            if (body) {
                parse_json_string(body, "expression", expression, sizeof(expression));
                double u = parse_json_double(body, "urgency");
                if (u > 0.0) urgency = u;
                double d = parse_json_double(body, "distance");
                if (d > 0.0) distance = d;
            }
            if (strlen(expression) == 0) strcpy(expression, "(U * 2) + (100 - D) / 5");

            double result = evaluate_priority_expression(expression, urgency, distance);
            char res[512];
            sprintf(res, "{\"expression\":\"%s\",\"urgency\":%.1f,\"distance\":%.1f,\"result\":%.2f}",
                    expression, urgency, distance, result);
            send_json_response(client_socket, res);
        }

        // POST /api/algo/greedy (Greedy Food Allocation Optimization)
        else if (strcmp(path, "/api/algo/greedy") == 0 && strcmp(method, "POST") == 0) {
            double capacity = 60.0;
            if (body) {
                double parsed = parse_json_double(body, "capacity");
                if (parsed > 0.0) capacity = parsed;
            }
            GreedyAllocationResult res = solve_greedy_vehicle_dispatch(*food_items, *food_count, capacity);
            char* json = (char*)malloc(32768);
            char buf[512];
            sprintf(json, "{\"capacity\":%.1f,\"vehicle_capacity\":%.1f,\"total_weight_loaded\":%.1f,\"total_value_achieved\":%.1f,\"items_count\":%d,\"items\":[",
                    res.vehicle_capacity, res.vehicle_capacity, res.total_weight_loaded, res.total_value_achieved, res.items_count);
            for (int i = 0; i < res.items_count; i++) {
                sprintf(buf, "{\"food_id\":\"%s\",\"name\":\"%s\",\"weight\":%.1f,\"urgency_score\":%.1f,\"value\":%.1f,\"ratio\":%.2f,\"taken_weight\":%.1f,\"taken_fraction\":%.2f}",
                        res.items[i].food_id, res.items[i].name, res.items[i].weight, res.items[i].urgency_score, res.items[i].value, res.items[i].ratio, res.items[i].taken_weight, res.items[i].taken_fraction);
                strcat(json, buf);
                if (i < res.items_count - 1) strcat(json, ",");
            }
            strcat(json, "],\"log\":\"");
            for (int k = 0; res.steps_log[k] != '\0'; k++) {
                if (res.steps_log[k] == '\n') strcat(json, "\\n");
                else if (res.steps_log[k] == '\"') strcat(json, "\\\"");
                else if (res.steps_log[k] == '\\') strcat(json, "\\\\");
                else {
                    int len = strlen(json);
                    json[len] = res.steps_log[k];
                    json[len + 1] = '\0';
                }
            }
            strcat(json, "\"}");
            send_json_response(client_socket, json);
            free(json);
        }

        // POST /api/algo/dp (Dynamic Programming 0/1 Knapsack)
        else if (strcmp(path, "/api/algo/dp") == 0 && strcmp(method, "POST") == 0) {
            int capacity = 50;
            if (body) {
                int parsed = parse_json_int(body, "capacity");
                if (parsed > 0) capacity = parsed;
            }
            DPResult res = solve_dp_knapsack(*food_items, *food_count, capacity);
            char* json = (char*)malloc(65536);
            char buf[512];
            sprintf(json, "{\"capacity\":%d,\"max_value\":%d,\"total_weight_selected\":%d,\"num_items\":%d,\"selected_count\":%d,\"items\":[",
                    res.capacity, res.max_value, res.total_weight_selected, res.num_items, res.selected_count);
            for (int i = 0; i < res.num_items; i++) {
                sprintf(buf, "{\"food_id\":\"%s\",\"name\":\"%s\",\"weight\":%d,\"value\":%d,\"is_selected\":%s}",
                        res.items[i].food_id, res.items[i].name, res.items[i].weight, res.items[i].value, res.items[i].is_selected ? "true" : "false");
                strcat(json, buf);
                if (i < res.num_items - 1) strcat(json, ",");
            }
            strcat(json, "],\"dp_table\":[");
            for (int r = 0; r <= res.dp_table_rows; r++) {
                strcat(json, "[");
                for (int c = 0; c < res.dp_table_cols; c++) {
                    char cell[16];
                    sprintf(cell, "%d", res.dp_table[r][c]);
                    strcat(json, cell);
                    if (c < res.dp_table_cols - 1) strcat(json, ",");
                }
                strcat(json, "]");
                if (r < res.dp_table_rows) strcat(json, ",");
            }
            sprintf(buf, "],\"explanation\":\"%s\"}", res.explanation);
            strcat(json, buf);
            send_json_response(client_socket, json);
            free(json);
        }

        // POST /api/algo/backtrack (Backtracking Exact Target Subset Sum)
        else if (strcmp(path, "/api/algo/backtrack") == 0 && strcmp(method, "POST") == 0) {
            double target = 45.0;
            if (body) {
                double parsed = parse_json_double(body, "target_weight");
                if (parsed > 0.0) target = parsed;
            }
            BacktrackSubsetResult res = solve_backtrack_target_allocation(*food_items, *food_count, target);
            char* json = (char*)malloc(32768);
            char buf[512];
            sprintf(json, "{\"target_weight\":%.1f,\"achieved_sum\":%.1f,\"solution_found\":%s,\"nodes_explored\":%d,\"branches_pruned\":%d,\"selected_count\":%d,\"selected_items\":[",
                    res.target_weight, res.achieved_sum, res.solution_found ? "true" : "false", res.nodes_explored, res.branches_pruned, res.selected_count);
            for (int i = 0; i < res.selected_count; i++) {
                int idx = res.selected_indices[i];
                if (idx < *food_count) {
                    sprintf(buf, "{\"id\":\"%s\",\"name\":\"%s\",\"quantity\":%.1f}", (*food_items)[idx].id, (*food_items)[idx].name, (*food_items)[idx].quantity);
                    strcat(json, buf);
                    if (i < res.selected_count - 1) strcat(json, ",");
                }
            }
            strcat(json, "],\"log\":\"");
            for (int k = 0; res.steps_log[k] != '\0'; k++) {
                if (res.steps_log[k] == '\n') strcat(json, "\\n");
                else if (res.steps_log[k] == '\"') strcat(json, "\\\"");
                else if (res.steps_log[k] == '\\') strcat(json, "\\\\");
                else {
                    int len = strlen(json);
                    json[len] = res.steps_log[k];
                    json[len + 1] = '\0';
                }
            }
            strcat(json, "\"}");
            send_json_response(client_socket, json);
            free(json);
        }

        // POST /api/algo/dijkstra (Greedy Shortest Path Router)
        else if (strcmp(path, "/api/algo/dijkstra") == 0 && strcmp(method, "POST") == 0) {
            char start_id[15] = "H101";
            if (body) {
                parse_json_string(body, "start_id", start_id, sizeof(start_id));
                if (strlen(start_id) == 0) strcpy(start_id, "H101");
            }
            DijkstraResult res = solve_dijkstra_routes(route_graph, start_id);
            char* json = (char*)malloc(16384);
            char buf[512];
            sprintf(json, "{\"start_id\":\"%s\",\"nodes\":[", res.start_vertex);
            for (int i = 0; i < res.num_vertices; i++) {
                sprintf(buf, "{\"id\":\"%s\",\"name\":\"%s\",\"min_distance\":%.1f,\"path\":\"%s\"}",
                        res.vertex_ids[i], res.vertex_names[i], res.min_distances[i], res.paths[i]);
                strcat(json, buf);
                if (i < res.num_vertices - 1) strcat(json, ",");
            }
            strcat(json, "]}");
            send_json_response(client_socket, json);
            free(json);
        }

        // POST /api/algo/tsp (Backtracking Delivery Tour TSP)
        else if (strcmp(path, "/api/algo/tsp") == 0 && strcmp(method, "POST") == 0) {
            char tour_path[512];
            double min_dist = 0.0;
            solve_backtracking_tour(route_graph, tour_path, &min_dist);
            char res[1024];
            sprintf(res, "{\"tour_path\":\"%s\",\"min_distance\":%.1f}", tour_path, min_dist);
            send_json_response(client_socket, res);
        }

        // GET /api/system/verify-engine and /api/system/phase-audit
        else if ((strcmp(path, "/api/system/verify-engine") == 0 || strcmp(path, "/api/system/phase-audit") == 0) && strcmp(method, "GET") == 0) {
            SystemIntegrityReport rep = run_system_verification(*food_items, *food_count, *donor_head, *ngo_head, route_graph);
            char json[2048];
            sprintf(json, "{\"all_passed\":%s,\"summary\":\"%s\","
                          "\"linear_structures\":{\"linked_list\":%s,\"stack_queue\":%s,\"expression_evaluator\":%s,\"expression_val\":%.2f},"
                          "\"trees_and_graphs\":{\"bst\":%s,\"traversals\":%s,\"graph_matrix\":%s,\"bfs\":%s,\"dfs\":%s},"
                          "\"searching_sorting\":{\"linear_search\":%s,\"binary_search\":%s,\"sorting_benchmark\":%s},"
                          "\"optimization\":{\"greedy_technique\":%s,\"dynamic_programming\":%s,\"backtracking\":%s}}",
                    rep.all_passed ? "true" : "false", rep.summary_message,
                    rep.linked_list_ok ? "true" : "false", rep.stack_queue_ok ? "true" : "false", rep.expression_ok ? "true" : "false", rep.expression_test_val,
                    rep.bst_ok ? "true" : "false", rep.traversals_ok ? "true" : "false", rep.graph_matrix_ok ? "true" : "false", rep.bfs_ok ? "true" : "false", rep.dfs_ok ? "true" : "false",
                    rep.linear_search_ok ? "true" : "false", rep.binary_search_ok ? "true" : "false", rep.sorting_ok ? "true" : "false",
                    rep.greedy_ok ? "true" : "false", rep.dp_ok ? "true" : "false", rep.backtracking_ok ? "true" : "false");
            send_json_response(client_socket, json);
        }


        /* --- DEDICATED VISUALIZER PLAYGROUND API ROUTES (100% C DSA Execution) --- */

        // Linked List visualizer prepend
        else if (strcmp(path, "/api/viz/ll/prepend") == 0 && strcmp(method, "POST") == 0 && body) {
            char val[50];
            parse_json_string(body, "val", val, sizeof(val));
            if (viz_ll_size < 100) {
                for (int i = viz_ll_size; i > 0; i--) strcpy(viz_ll[i], viz_ll[i-1]);
                strcpy(viz_ll[0], val);
                viz_ll_size++;
            }
            // serialize
            char json[BUFFER_SIZE] = "[";
            for (int i = 0; i < viz_ll_size; i++) {
                char node[128];
                sprintf(node, "\"%s\"", viz_ll[i]);
                strcat(json, node);
                if (i < viz_ll_size - 1) strcat(json, ",");
            }
            strcat(json, "]");
            send_json_response(client_socket, json);
        }
        // Linked List visualizer delete
        else if (strcmp(path, "/api/viz/ll/delete") == 0 && strcmp(method, "POST") == 0 && body) {
            char val[50];
            parse_json_string(body, "val", val, sizeof(val));
            int found_idx = -1;
            for (int i = 0; i < viz_ll_size; i++) {
                if (strcmp(viz_ll[i], val) == 0) { found_idx = i; break; }
            }
            if (found_idx != -1) {
                for (int i = found_idx; i < viz_ll_size - 1; i++) strcpy(viz_ll[i], viz_ll[i+1]);
                viz_ll_size--;
            }
            char json[BUFFER_SIZE] = "[";
            for (int i = 0; i < viz_ll_size; i++) {
                char node[128];
                sprintf(node, "\"%s\"", viz_ll[i]);
                strcat(json, node);
                if (i < viz_ll_size - 1) strcat(json, ",");
            }
            strcat(json, "]");
            send_json_response(client_socket, json);
        }

        // Queue visualizer enqueue
        else if (strcmp(path, "/api/viz/q/enqueue") == 0 && strcmp(method, "POST") == 0 && body) {
            char val[50];
            parse_json_string(body, "val", val, sizeof(val));
            if (viz_q_size < 100) {
                strcpy(viz_q[viz_q_size], val);
                viz_q_size++;
            }
            char json[BUFFER_SIZE] = "[";
            for (int i = 0; i < viz_q_size; i++) {
                char node[128];
                sprintf(node, "\"%s\"", viz_q[i]);
                strcat(json, node);
                if (i < viz_q_size - 1) strcat(json, ",");
            }
            strcat(json, "]");
            send_json_response(client_socket, json);
        }
        // Queue visualizer dequeue
        else if (strcmp(path, "/api/viz/q/dequeue") == 0 && strcmp(method, "POST") == 0) {
            if (viz_q_size > 0) {
                for (int i = 0; i < viz_q_size - 1; i++) strcpy(viz_q[i], viz_q[i+1]);
                viz_q_size--;
            }
            char json[BUFFER_SIZE] = "[";
            for (int i = 0; i < viz_q_size; i++) {
                char node[128];
                sprintf(node, "\"%s\"", viz_q[i]);
                strcat(json, node);
                if (i < viz_q_size - 1) strcat(json, ",");
            }
            strcat(json, "]");
            send_json_response(client_socket, json);
        }

        // Stack visualizer push
        else if (strcmp(path, "/api/viz/stack/push") == 0 && strcmp(method, "POST") == 0 && body) {
            char val[50];
            parse_json_string(body, "val", val, sizeof(val));
            if (viz_s_size < 100) {
                strcpy(viz_s[viz_s_size], val);
                viz_s_size++;
            }
            char json[BUFFER_SIZE] = "[";
            for (int i = 0; i < viz_s_size; i++) {
                char node[128];
                sprintf(node, "\"%s\"", viz_s[i]);
                strcat(json, node);
                if (i < viz_s_size - 1) strcat(json, ",");
            }
            strcat(json, "]");
            send_json_response(client_socket, json);
        }
        // Stack visualizer pop
        else if (strcmp(path, "/api/viz/stack/pop") == 0 && strcmp(method, "POST") == 0) {
            if (viz_s_size > 0) {
                viz_s_size--;
            }
            char json[BUFFER_SIZE] = "[";
            for (int i = 0; i < viz_s_size; i++) {
                char node[128];
                sprintf(node, "\"%s\"", viz_s[i]);
                strcat(json, node);
                if (i < viz_s_size - 1) strcat(json, ",");
            }
            strcat(json, "]");
            send_json_response(client_socket, json);
        }

        // BST Visualizer insert
        else if (strcmp(path, "/api/viz/bst/insert") == 0 && strcmp(method, "POST") == 0 && body) {
            int val = parse_json_int(body, "val");
            viz_bst_root = insert_viz_bst(viz_bst_root, val);
            char json[BUFFER_SIZE] = "";
            serialize_viz_bst(viz_bst_root, json);
            send_json_response(client_socket, json);
        }
        // BST Visualizer delete
        else if (strcmp(path, "/api/viz/bst/delete") == 0 && strcmp(method, "POST") == 0 && body) {
            int val = parse_json_int(body, "val");
            viz_bst_root = delete_viz_bst(viz_bst_root, val);
            char json[BUFFER_SIZE] = "";
            serialize_viz_bst(viz_bst_root, json);
            send_json_response(client_socket, json);
        }

        // Heap Visualizer insert
        else if (strcmp(path, "/api/viz/heap/insert") == 0 && strcmp(method, "POST") == 0 && body) {
            int val = parse_json_int(body, "val");
            insert_viz_heap(val);
            char json[BUFFER_SIZE] = "[";
            for (int i = 0; i < viz_heap_size; i++) {
                char num[32];
                sprintf(num, "%d", viz_heap[i]);
                strcat(json, num);
                if (i < viz_heap_size - 1) strcat(json, ",");
            }
            strcat(json, "]");
            send_json_response(client_socket, json);
        }
        // Heap Visualizer extract
        else if (strcmp(path, "/api/viz/heap/extract") == 0 && strcmp(method, "POST") == 0) {
            extract_min_viz_heap();
            char json[BUFFER_SIZE] = "[";
            for (int i = 0; i < viz_heap_size; i++) {
                char num[32];
                sprintf(num, "%d", viz_heap[i]);
                strcat(json, num);
                if (i < viz_heap_size - 1) strcat(json, ",");
            }
            strcat(json, "]");
            send_json_response(client_socket, json);
        }

        else {
            // Not Found
            const char* not_found = "HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\nConnection: close\r\n\r\n";
            send(client_socket, not_found, (int)strlen(not_found), 0);
        }

        closesocket(client_socket);
    }

    // Clean up playground BST
    free_viz_bst(viz_bst_root);

    closesocket(server_socket);
    WSACleanup();
}
