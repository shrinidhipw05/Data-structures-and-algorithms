#include <stdio.h>
#include <limits.h>

#define MAX 100

// Function to find vertex with minimum distance
int minDistance(int dist[], int visited[], int n) {
    int min = INT_MAX, min_index = -1;
    for(int i=0;i<n;i++)
    {
        if(visited[i]==0 && dist[i]<=min){
            min=dist[i];
            min_index=i;
        }
    }
   return min_index;
}

// Function to print path recursively
void printPath(int parent[], int j) {
    if (parent[j]==-1) { 
        printf("%d ", j);
        return;
    }

    printPath(parent,parent[j]);
    
    printf("%d ", j);
}

// Dijkstra Algorithm
void dijkstra(int graph[MAX][MAX], int n, int src) {
    int dist[MAX];
    int visited[MAX];
    int parent[MAX];

    
    for(int i=0;i<n;i++)
    {
        dist[i]=INT_MAX;
        visited[i]=0;
        parent[i]=-1;
    }


    dist[src]=0;
    //visited[src]=1;
    for(int count=0;count<n-1;count++){
        int u=minDistance(dist,visited,n);
        if(u==-1){
            break;
        }
        visited[u]=1;
        for(int v=0;v<n;v++){
            if(!visited[v] && graph[u][v]!=0 && dist[u]!=INT_MAX && dist[u]+graph[u][v]<dist[v])
            {
                dist[v]=dist[u]+graph[u][v];
               // visited[v]=1;
                parent[v]=u;
            }
        }
    }






    // Output 
    printf("\nRouter %d Routing Table:\n", src);
    printf("Destination\tCost\tPath\n");

    for (int i = 0; i < n; i++) {
        if (i != src) {
            printf("%d\t\t%d\t", i, dist[i]);
            printPath(parent,i);
            printf("\n");
        }
    }
}

int main() {
    int n, src;
    int graph[MAX][MAX];

    printf("Enter number of routers: ");
    scanf("%d",&n);

    printf("Enter weighted adjacency matrix:\n");
    printf("(Enter 0 if no direct link)\n");

    for(int i=0;i<n;i++)
    {
        for(int j=0;j<n;j++){
    scanf("%d",&graph[i][j]);
        }
    }
    

    printf("Enter source router: ");
    scanf("%d",&src);

    dijkstra(graph,n,src);
    

    return 0;
}
