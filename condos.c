#include <stdio.h>
#include <stdlib.h>

#define MAX 10  // Maximum number of vertices

// Structure for adjacency list node
struct Node {
    int vertex;
    struct Node* next;
};

// Structure for graph
struct Graph {
    int vcount;
    struct Node* adjList[MAX];
    int visited[MAX];
};

// Function to create a new graph
struct Graph* createGraph(int vertices) {
    //Allocate memory
    //write your code
   struct Graph* graph=(struct Graph*)malloc(sizeof(struct Graph));
graph->vcount=vertices;
    for (int i=0;i<vertices;i++) {
        //initialize the adjacency list of each node to NULL and visited list
        //write your code
        graph->adjList[i]=NULL;
        graph->visited[i]=0;
    }
    return graph;
}

// Function to create a new node
struct Node* createNode(int v) {
    //allocate memory for a node and initialize the members
    //write your code
    struct Node* newNode=(struct Node*)malloc(sizeof(struct Node));
    newNode->vertex=v;
    newNode->next=NULL;
    return newNode;
}

// Function to add an edge to the graph
void addEdge(struct Graph* graph, int src, int dest) {
    //create a node. and add it to the source and destination's adjacency list
    //node will be added at the beginning of the lists.
    //write your code
     struct Node* newNode=(struct Node*)malloc(sizeof(struct Node));
     newNode=createNode(dest);
     newNode->next=graph->adjList[src];
    graph->adjList[src]=newNode;
    
    newNode=createNode(src);
    newNode->next=graph->adjList[dest];
    graph->adjList[dest]=newNode;
    

}

// Implement DFS using recursion
//If the adjacent vertex is not visited, run DFS on that and mark it visited
void DFS(struct Graph* graph, int v) {
    printf("%d ", v);
    //write your code
    graph->visited[v]=1;
    //visit the adjacency list of v
    //write your code
    while (graph->adjList[v]!=NULL) {
        //write your code
        int cv=graph->adjList[v]->vertex;
        if(graph->adjList[cv] && !graph->visited[cv])
        DFS(graph,cv);
        graph->adjList[v]=graph->adjList[v]->next;
    }
}

// Function to find connected components
void findConnectedComponents(struct Graph* graph) {
    //initialize componentCount
    //write your code
    int v=graph->vcount;
    int componentCount=0;
    for (int i=0;i<v;i++) {
        if (!graph->visited[i]) {
            printf("Component %d: ", ++componentCount);
            printf("[");
            //write your code
            DFS(graph,i);
            printf("]");
            printf("\n");
        }
    }
    
    printf("Total Connected Components: %d\n", componentCount);
}

int main() {
    int vcount, edgecount, u, v;
    
    printf("Enter number of vertices: ");
    scanf("%d", &vcount);
    struct Graph* graph=createGraph(vcount);
    //write your code
    
    printf("Enter number of edges: ");
    scanf("%d", &edgecount);
    
    printf("Enter edges (u v):\n");
    for (int i = 0; i < edgecount; i++) {
        scanf("%d %d", &u, &v);
        //write your code
        addEdge(graph,u,v);
    }
    
    //write your code
    findConnectedComponents(graph);
    return 0;
}