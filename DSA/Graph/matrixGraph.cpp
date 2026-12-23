#include <iostream>
#include <vector>
using namespace std;

class queue
{
public:
    int front;
    int rear;
    int *data;
    int capacity;
    int size;
    queue(int capacity)
    {
        this->capacity = capacity;
        front = -1;
        rear = -1;
        data = new int[capacity];
        size = 0;
    }

    int nextRear()
    {
        return (rear + 1) % capacity;
    }
    int nextFront()
    {
        return (front - 1 + capacity) % capacity;
    }
    int enqeue(int value)
    {
        if (isFull())
            return -1;
        if (isEmpty())
            front = 0;

        rear = nextRear();
        data[rear] = value;
        size++;

        return value;
    }
    bool isFull()
    {
        return !isEmpty() && nextRear() == front;
    }
    bool isEmpty()
    {
        return front == -1;
    }

    int deqeue()
    {
        if (isEmpty())
            return -1;
        int x = data[front];
        if (front == rear) // if it is last elemnt
            front = rear = -1;
        else
            front = nextFront();
        return x;
    }
};
class graphMatrix
{
public:
    vector<vector<int>> graph;
    graphMatrix(int vertices) : graph(vertices, vector<int>(vertices, 0))
    {
    }
    void insertEdge(int vertice, int edgeConnected)
    {
        int n = graph.size();
        if (vertice < 0 || vertice >= n ||
            edgeConnected < 0 || edgeConnected >= n)
            return;
        graph[vertice][edgeConnected] = 1;
    }
    void RemoveEdge(int vertice, int edgeDisconnected)
    {
        int n = graph.size();
        if (vertice < 0 || vertice >= n ||
            edgeDisconnected < 0 || edgeDisconnected >= n)
            return;
        graph[vertice][edgeDisconnected] = 0;
    }
    void insertVertice(int vertice)
    {
        if (vertice < 0 || vertice > graph.size() - 1)
            return;
        for (auto &row : graph) // refernce row 1 by 1 from graph
        {
            row.push_back(0); // push bact will insert new colum at end, this loop will insert whole rows mei last pr new column add kre ga by default 0 value mean no edge
        }
        int n = graph.size();
        graph.push_back(vector<int>(n + 1, 0));
    }
    bool isAdjacent(int u, int v)
    {
        int n = graph.size();
        if (u < 0 || v < 0 || u >= n || v >= n)
            return false;
        if (graph[u][v] == 0)
            return false;
        return true;
    }
    void display()
    {
        for (int i = 0; i < graph.size(); i++)
        {
            for (int j = 0; j < graph[i].size(); j++)
            {
                cout << graph[i][j] << " ";
            }
            cout << endl;
        }
    }
    bool deleteVertice(int v)
    {
        int graphSize = graph.size();
        if (v < 0 || v >= graphSize)
            return false;
        for (auto &row : graph)
        {
            row.erase(row.begin() + v); // take every row and delte that vertice column
        }
        graph.erase(graph.begin() + v);
    }
    void bfs(int a)
    {
        vector<bool> visited(graph.size(), false);
        queue q(10);
        q.enqeue(a);
        visited[a] = true;
        while (!q.isEmpty())
        {
            int x = q.deqeue();
            cout << x << "->";
            for (int i = 0; i < graph.size(); i++)
            {
                if (graph[x][i] == 1 && !visited[i])
                {
                    q.enqeue(graph[x][i]);
                    visited[i] = true;
                }
            }
        }
    }

    void dfs(int n, vector<bool> &visited)
    {
        visited[n] = true;
        cout << n << "->";
        for (int i = 0; i < graph.size(); i++)
        {
            if (graph[n][i] == 1 && !visited[i])
            {
                dfs(i, visited);
            }
        }
    }
};
int main()
{

    graphMatrix *graph = new graphMatrix(5);

    graph->insertVertice(1);
    graph->insertVertice(2);
    graph->insertVertice(3);

    graph->insertVertice(4);
    graph->insertVertice(5);

    graph->insertEdge(1, 6);
    graph->insertEdge(1, 3);
    graph->insertEdge(1, 1);
    graph->insertEdge(4, 6);
    graph->insertEdge(6, 6);
    graph->insertEdge(3, 8);
    graph->insertEdge(4, 9);
    graph->insertEdge(5, 4);
    graph->insertEdge(6, 6);

    graph->display();

    cout << endl;
    if (graph->isAdjacent(6, 6))
        cout << "6,6 is Adjacent\n";
    else
        cout << "6,6 is not adjacent\n";
    return 0;
}