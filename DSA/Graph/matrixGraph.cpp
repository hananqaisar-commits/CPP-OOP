#include <iostream>
#include <vector>
using namespace std;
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
};
int main()
{

    return 0;
}