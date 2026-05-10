#include <stdio.h>
#include <stdlib.h>

#define INF 99999

// --- Structures from your diagram ---
typedef struct AdjNode {
    int dest;
    int weight;
    struct AdjNode* next;
} AdjNode;

typedef struct {
    AdjNode* head;
} AdjList;

typedef struct {
    int numV;
    AdjList* array;
} Graph;

// --- Helper Functions to build the graph ---
Graph* createGraph(int V) {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    graph->numV = V;
    graph->array = (AdjList*)malloc(V * sizeof(AdjList));
    for (int i = 0; i < V; i++) {
        graph->array[i].head = NULL;
    }
    return graph;
}

void addEdge(Graph* graph, int u, int v, int w) {
    AdjNode* newNode = (AdjNode*)malloc(sizeof(AdjNode));
    newNode->dest = v;
    newNode->weight = w;
    newNode->next = graph->array[u].head;
    graph->array[u].head = newNode;
}

// --- Bellman-Ford using Adjacency List ---
void bellmanFord(Graph* graph, int src) {
    int V = graph->numV;
    int dist[V];

    for (int i = 0; i < V; i++) dist[i] = INF;
    dist[src] = 0;

    for (int i = 1; i < V; i++) {
        for (int u = 0; u < V; u++) {
            AdjNode* temp = graph->array[u].head;
            while (temp != NULL) {
                if (dist[u] != INF && dist[u] + temp->weight < dist[temp->dest]) {
                    dist[temp->dest] = dist[u] + temp->weight;
                }
                temp = temp->next;
            }
        }
    }

    // Negative cycle check
    for (int u = 0; u < V; u++) {
        AdjNode* temp = graph->array[u].head;
        while (temp != NULL) {
            if (dist[u] != INF && dist[u] + temp->weight < dist[temp->dest]) {
                printf("Graph contains negative weight cycle!\n");
                return;
            }
            temp = temp->next;
        }
    }

    printf("Bellman-Ford Results (Starting from Vertex %d):\n", src);
    printf("Vertex \t Distance from Source\n");
    for (int i = 0; i < V; i++) {
        if (dist[i] == INF) printf("%d \t INF\n", i);
        else printf("%d \t %d\n", i, dist[i]);
    }
}

// --- The Main Function ---
int main() {
    // According to your pic, we have 3 vertices (0, 1, 2)
    int V = 3; 
    Graph* graph = createGraph(V);

    // Adding edges exactly from the "Edges" table in your image
    // u  v  w
    addEdge(graph, 1, 0, 4);
    addEdge(graph, 1, 2, 3);
    addEdge(graph, 2, 0, 1);

    // Running Bellman-Ford starting from vertex 1
    bellmanFord(graph, 1);

    return 0;
}