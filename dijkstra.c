#include <stdio.h>
#include <limits.h>

#define MAX 100

// Function to find vertex with minimum distance
int minDistance(int dist[], int visited[], int n) {
    int min = INT_MAX, min_index = -1;

    for (int v = 0; v < n; v++) {
        if (visited[v] == 0 && dist[v] <= min) {
            min = dist[v];
            min_index = v;
        }
    }
    return min_index;
}

// Function to print path recursively (from source to j)
void printPath(int parent[], int j) {
    // Base Case: If j is source (parent is -1)
    if (parent[j] == -1) {
        printf("%d ", j);
        return;
    }
    printPath(parent, parent[j]);
    printf("-> %d ", j);
}

// Dijkstra Algorithm
void dijkstra(int graph[MAX][MAX], int n, int src) {
    int dist[MAX];
    int visited[MAX];
    int parent[MAX];

    // Initialize all distances as INFINITY and visited as false
    for (int i = 0; i < n; i++) {
        parent[src] = -1;
        dist[i] = INT_MAX;
        visited[i] = 0;
    }

    dist[src] = 0;

    // Find shortest path for all vertices
    for (int count = 0; count < n - 1; count++) {
        int u = minDistance(dist, visited, n);

        if (u == -1) break; // Remaining vertices are unreachable

        visited[u] = 1;

        // Update dist value of the adjacent vertices
        for (int v = 0; v < n; v++) {
            // Update dist[v] only if it's not visited, there is an edge,
            // and the total weight of path from src to v through u is smaller than current dist[v]
            if (!visited[v] && graph[u][v] != 0 && dist[u] != INT_MAX 
                && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                parent[v] = u;
            }
        }
    }

    // Output 
    printf("\nRouter %d Routing Table:\n", src);
    printf("Destination\tCost\tPath\n");

    for (int i = 0; i < n; i++) {
        if (i != src) {
            printf("%d\t\t", i);
            if (dist[i] == INT_MAX) {
                printf("INF\tNo Path");
            } else {
                printf("%d\t", dist[i]);
                printPath(parent, i);
            }
            printf("\n");
        }
    }
}

int main() {
    int n, src;
    int graph[MAX][MAX];

    printf("Enter number of routers: ");
    if (scanf("%d", &n) != 1) return 1;

    printf("Enter weighted adjacency matrix:\n");
    printf("(Enter 0 if no direct link)\n");

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &graph[i][j]);
        }
    }

    printf("Enter source router: ");
    scanf("%d", &src);

    if (src >= 0 && src < n) {
        dijkstra(graph, n, src);
    } else {
        printf("Invalid source router.\n");
    }

    return 0;
}