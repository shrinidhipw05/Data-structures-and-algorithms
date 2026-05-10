#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

// Define the maximum number of vertices
#define MAX 100 
int in_degree[MAX];

// Queue structure for Kahn's algorithm
struct Queue{
    int items[MAX];
    int front, rear;
};

// Function to initialize the adjacency matrix
void initializeGraph(int graph[MAX][MAX], int vcount){
    int i,j;
    for(i = 0; i < vcount; i++){
        for(j = 0; j < vcount; j++){
            graph[i][j] = 0;
        }
        in_degree[i] = 0;
    }
}

// Initialize the queue
void initQueue(struct Queue *q) {
    q->front = q->rear = -1;
}

// Check if the queue is empty
int isEmpty(struct Queue *q) {
    return q->front == -1;
}

// Enqueue an element
void enqueue(struct Queue *q, int value) {
    if (q->rear == MAX - 1) 
        return; // Overflow
    if (q->front == -1) 
        q->front = 0;
    q->items[++q->rear] = value;
}

// Dequeue an element
int dequeue(struct Queue *q) {
    if (isEmpty(q)) return -1; // Underflow
    int item = q->items[q->front];
    if (q->front >= q->rear) 
        q->front = q->rear = -1; // Reset queue
    else 
        q->front++;
    return item;
}

// Function to perform topological sorting (Kahn's Algorithm)
void topologicalSort(int n, int graph[MAX][MAX]) {
    int count = 0;
    int ordering[MAX];

    struct Queue q;
    initQueue(&q);

    // 1. Calculate indegree of all vertices
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (graph[i][j] == 1) {
                in_degree[j]++;
            }
        }
    }
    
    // 2. Enqueue all vertices with in-degree 0
    for (int i = 0; i < n; i++) {
        if (in_degree[i] == 0) {
            enqueue(&q, i);
        }
    }

    // 3. Process the queue
    while (!isEmpty(&q)) {
        int u = dequeue(&q);
        
        // Add the vertex u to the ordering
        ordering[count++] = u;

        // Reduce the in-degree of adjacent vertices
        for (int v = 0; v < n; v++) {
            if (graph[u][v] == 1) {
                in_degree[v]--;
                
                // If in-degree becomes 0, enqueue it
                if (in_degree[v] == 0) {
                    enqueue(&q, v);
                }
            }
        }
    }

    // Check if there was a cycle (count should equal n)
    if (count < n) {
        printf("Cycle detected! Topological sorting is not possible.\n");
        return;
    }

    // Print the topological order
    printf("Valid course order: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", ordering[i]);
    }
    printf("\n");
}

int main() {
    int V, E, u, v;
    int graph[MAX][MAX];
    
    printf("Enter number of courses (vertices): ");
    if (scanf("%d", &V) != 1) return 1;
    
    initializeGraph(graph, V);

    printf("Enter number of prerequisite relations (edges): ");
    scanf("%d", &E);

    printf("Enter the prerequisite pairs (course A depends on course B as A B):\n");
    for (int i = 0; i < E; i++) {
        scanf("%d %d", &u, &v);
        if (u < V && v < V) {
            graph[u][v] = 1;  // Directed edge u -> v (v depends on u)
        }
    }

    topologicalSort(V, graph);

    return 0;
}