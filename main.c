
#include <stdio.h>

#define MAX 50
#define INF 999999

// Store network link information
struct Link
{
    int u, v;
    int cost;
    int latency;
    int bandwidth;
};

struct Link edge[200];

char building[MAX][50];

int graph[MAX][MAX];
int capacity[MAX][MAX];

int V, E;

// Function declarations
void enterData();
void displayData();
void kruskal();
void dijkstra();
void fordFulkerson();
void quickSort(int low, int high);
int partition(int low, int high);
int find(int parent[], int x);
void unionSet(int parent[], int a, int b);
int bfs(int residual[MAX][MAX], int s, int t, int parent[]);


// 1. Enter Network Data
void enterData()
{
    int i, u, v;

    printf("\nEnter number of buildings: ");
    scanf("%d", &V);

    if (V < 1 || V > MAX)
    {
        printf("Invalid number of buildings!\n");
        V = 0;
        return;
    }

    printf("\nEnter building names:\n");

    for (i = 0; i < V; i++)
    {
        printf("Building %d: ", i);
        scanf("%49s", building[i]);
    }

    printf("\nEnter number of links: ");
    scanf("%d", &E);

    if (E < 0 || E > 200)
    {
        printf("Invalid number of links!\n");
        V = 0;
        E = 0;
        return;
    }

    for (i = 0; i < V; i++)
    {
        for (int j = 0; j < V; j++)
        {
            graph[i][j] = 0;
            capacity[i][j] = 0;
        }
    }

    printf("\nEnter Link Details:\n");

    for (i = 0; i < E; i++)
    {
        printf("\nLink %d\n", i + 1);

        printf("From: ");
        scanf("%d", &u);

        printf("To: ");
        scanf("%d", &v);

        printf("Installation Cost: ");
        scanf("%d", &edge[i].cost);

        printf("Latency: ");
        scanf("%d", &edge[i].latency);

        printf("Bandwidth: ");
        scanf("%d", &edge[i].bandwidth);

        if (u < 0 || u >= V || v < 0 || v >= V ||
            u == v || edge[i].cost < 0 ||
            edge[i].latency <= 0 || edge[i].bandwidth < 0)
        {
            printf("Invalid data! Try again.\n");
            i--;
            continue;
        }

        edge[i].u = u;
        edge[i].v = v;

        graph[u][v] = edge[i].latency;
        graph[v][u] = edge[i].latency;

        capacity[u][v] += edge[i].bandwidth;
    }

    printf("\nNetwork data saved successfully!\n");
}


// 2. Display Network
void displayData()
{
    int i;

    if (V == 0)
    {
        printf("\nPlease enter network data first!\n");
        return;
    }

    printf("\n========== NETWORK INFORMATION ==========\n");

    printf("\nBuilding List:\n");

    for (i = 0; i < V; i++)
    {
        printf("%d. %s\n", i, building[i]);
    }

    printf("\nNetwork Links:\n");

    printf("\nFrom\tTo\tCost\tLatency\tBandwidth\n");

    for (i = 0; i < E; i++)
    {
        printf("%d\t%d\t%d\t%d\t%d\n",
               edge[i].u,
               edge[i].v,
               edge[i].cost,
               edge[i].latency,
               edge[i].bandwidth);
    }
}


// 3. Find Function for Kruskal
int find(int parent[], int x)
{
    if (parent[x] != x)
    {
        parent[x] = find(parent, parent[x]);
    }

    return parent[x];
}


// Union Function
void unionSet(int parent[], int a, int b)
{
    int x = find(parent, a);
    int y = find(parent, b);

    parent[x] = y;
}


// 4. Kruskal Algorithm
void kruskal()
{
    int parent[MAX];
    int i, j;
    int totalCost = 0;
    int count = 0;

    if (V == 0)
    {
        printf("\nEnter network data first!\n");
        return;
    }

    // Sort links by installation cost
    for (i = 0; i < E - 1; i++)
    {
        for (j = 0; j < E - i - 1; j++)
        {
            if (edge[j].cost > edge[j + 1].cost)
            {
                struct Link temp = edge[j];
                edge[j] = edge[j + 1];
                edge[j + 1] = temp;
            }
        }
    }

    for (i = 0; i < V; i++)
    {
        parent[i] = i;
    }

    printf("\n========== KRUSKAL MST ==========\n");

    for (i = 0; i < E && count < V - 1; i++)
    {
        int u = edge[i].u;
        int v = edge[i].v;

        if (find(parent, u) != find(parent, v))
        {
            printf("%s - %s : %d BDT\n",
                   building[u],
                   building[v],
                   edge[i].cost);

            unionSet(parent, u, v);

            totalCost += edge[i].cost;
            count++;
        }
    }

    if (count != V - 1)
    {
        printf("Network is disconnected!\n");
        return;
    }

    printf("\nTotal Minimum Cost = %d BDT\n", totalCost);
}


// 5. Dijkstra Algorithm
void dijkstra()
{
    int dist[MAX];
    int visited[MAX] = {0};
    int parent[MAX];

    int source;
    int i, j, u;

    if (V == 0)
    {
        printf("\nEnter network data first!\n");
        return;
    }

    printf("\nEnter source building (0-%d): ", V - 1);
    scanf("%d", &source);

    if (source < 0 || source >= V)
    {
        printf("Invalid source!\n");
        return;
    }

    for (i = 0; i < V; i++)
    {
        dist[i] = INF;
        parent[i] = -1;
    }

    dist[source] = 0;

    for (i = 0; i < V - 1; i++)
    {
        int min = INF;
        u = -1;

        for (j = 0; j < V; j++)
        {
            if (!visited[j] && dist[j] < min)
            {
                min = dist[j];
                u = j;
            }
        }

        if (u == -1)
            break;

        visited[u] = 1;

        for (j = 0; j < V; j++)
        {
            if (!visited[j] && graph[u][j] > 0 &&
                dist[u] + graph[u][j] < dist[j])
            {
                dist[j] = dist[u] + graph[u][j];
                parent[j] = u;
            }
        }
    }

    printf("\n========== DIJKSTRA SHORTEST PATH ==========\n");

    for (i = 0; i < V; i++)
    {
        if (dist[i] == INF)
        {
            printf("%s : Unreachable\n", building[i]);
            continue;
        }

        int path[MAX];
        int count = 0;
        int current = i;

        while (current != -1)
        {
            path[count++] = current;
            current = parent[current];
        }

        printf("\n%s : ", building[i]);

        for (j = count - 1; j >= 0; j--)
        {
            printf("%s", building[path[j]]);

            if (j > 0)
                printf(" -> ");
        }

        printf("\nLatency = %d ms\n", dist[i]);
    }
}


// 6. BFS for Ford-Fulkerson
int bfs(int residual[MAX][MAX], int s, int t, int parent[])
{
    int visited[MAX] = {0};
    int queue[MAX];

    int front = 0;
    int rear = 0;

    queue[rear++] = s;
    visited[s] = 1;
    parent[s] = -1;

    while (front < rear)
    {
        int u = queue[front++];

        for (int v = 0; v < V; v++)
        {
            if (!visited[v] && residual[u][v] > 0)
            {
                queue[rear++] = v;
                parent[v] = u;
                visited[v] = 1;

                if (v == t)
                    return 1;
            }
        }
    }

    return 0;
}


// 7. Ford-Fulkerson Algorithm
void fordFulkerson()
{
    int residual[MAX][MAX];
    int parent[MAX];

    int source, sink;
    int maxFlow = 0;

    int i, j, u, v;

    if (V == 0)
    {
        printf("\nEnter network data first!\n");
        return;
    }

    printf("\nEnter source building: ");
    scanf("%d", &source);

    printf("Enter target building: ");
    scanf("%d", &sink);

    if (source < 0 || source >= V ||
        sink < 0 || sink >= V || source == sink)
    {
        printf("Invalid source or target!\n");
        return;
    }

    for (i = 0; i < V; i++)
    {
        for (j = 0; j < V; j++)
        {
            residual[i][j] = capacity[i][j];
        }
    }

    while (bfs(residual, source, sink, parent))
    {
        int pathFlow = INF;

        for (v = sink; v != source; v = parent[v])
        {
            u = parent[v];

            if (residual[u][v] < pathFlow)
            {
                pathFlow = residual[u][v];
            }
        }

        for (v = sink; v != source; v = parent[v])
        {
            u = parent[v];

            residual[u][v] -= pathFlow;
            residual[v][u] += pathFlow;
        }

        maxFlow += pathFlow;
    }

    printf("\n========== MAXIMUM BANDWIDTH ==========\n");

    printf("Source: %s\n", building[source]);
    printf("Target: %s\n", building[sink]);

    printf("Maximum Bandwidth = %d Mbps\n", maxFlow);
}


// 8. Quick Sort Partition
int partition(int low, int high)
{
    int pivot = edge[high].bandwidth;
    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        if (edge[j].bandwidth > pivot)
        {
            i++;

            struct Link temp = edge[i];
            edge[i] = edge[j];
            edge[j] = temp;
        }
    }

    struct Link temp = edge[i + 1];
    edge[i + 1] = edge[high];
    edge[high] = temp;

    return i + 1;
}


// 9. Quick Sort
void quickSort(int low, int high)
{
    if (low < high)
    {
        int pi = partition(low, high);

        quickSort(low, pi - 1);
        quickSort(pi + 1, high);
    }
}


// Sort Network Links
void sortLinks()
{
    if (V == 0)
    {
        printf("\nEnter network data first!\n");
        return;
    }

    if (E == 0)
    {
        printf("\nNo links available!\n");
        return;
    }

    quickSort(0, E - 1);

    printf("\n========== SORTED NETWORK LINKS ==========\n");

    printf("\nFrom\tTo\tBandwidth\n");

    for (int i = 0; i < E; i++)
    {
        printf("%d\t%d\t%d Mbps\n",
               edge[i].u,
               edge[i].v,
               edge[i].bandwidth);
    }
}


// 10. Main Function
int main()
{
    int choice;

    do
    {
        printf("\n\n======================================");
        printf("\n CAMPUS NETWORK & BANDWIDTH SYSTEM");
        printf("\n======================================");

        printf("\n1. Enter Network Data");
        printf("\n2. Display Network");
        printf("\n3. Minimum Cost Cabling)");
        printf("\n4. Shortest Path");
        printf("\n5. Maximum Bandwidth");
        printf("\n6. Sort Links");
        printf("\n0. Exit");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                enterData();
                break;

            case 2:
                displayData();
                break;

            case 3:
                kruskal();
                break;

            case 4:
                dijkstra();
                break;

            case 5:
                fordFulkerson();
                break;

            case 6:
                sortLinks();
                break;

            case 0:
                printf("\nThank you for using the system!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 0);

    return 0;
}

