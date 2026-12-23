#include <iostream>
#include <vector>
using namespace std;

struct node
{
    int data;
    node *next;
    node(int value)
    {
        this->data = value;
        this->next = nullptr;
    }
};
class queue
{
public:
    node *front;
    node *rear;
    queue()
    {
        front = nullptr;
        rear = nullptr;
    }

    bool isEmpty()
    {
        return front == nullptr;
    }
    void enqeue(int x)
    {
        node *currentNode = new node(x);
        if (rear == nullptr) // it mean queue is empty
        {
            rear = front = currentNode;
            return;
        } // now link current node at rear side
        rear->next = currentNode;
        rear = currentNode;
    }
    int deqeue()
    {
        if (front == nullptr)
            return -1;
        else if (front == rear) // if it is last node in the list then front and rear must nullptr krna hai
        {
            node *victim = front;
            front = rear = nullptr;
            int vertex = victim->data;
            delete victim;
            return vertex;
        }
        node *victim = front;
        int vertex = victim->data;
        front = front->next;
        delete victim;
        return vertex;
    }

    void display()
    {
        node *current = front;
        while (current != nullptr)
        {
            cout << current->data << "->";
            current = current->next;
        }
        cout << "NULL\n";
    }
};
class listGraph
{
    vector<node *> head;
    int vertexCount = 0;

public:
    void insertVertex()
    {
        head.push_back(nullptr);
        vertexCount++;
    }
    int removeEdge(int a, int b)
    {
        if (head[a] == nullptr)
            return -1;
        node *current = nullptr;
        current = head[a]->next;
        node *previous = nullptr;
        while (current != nullptr)
        {
            if (current->data == b)
            {
                node *victim = current;
                previous->next = current->next;
                int x = victim->data;
                delete victim;
                return x;
            }
            previous = current;
            current = current->next;
        }
        return -1;
    }
    bool searchEdge(int a, int b)
    {
        if (head[a] == nullptr)
            return false;

        node *current = head[a]->next;
        while (current != nullptr)
        {
            if (current->data == b)
            {
                return true;
            }
            current = current->next;
        }
        return false;
    }
    void insertEdge(int a, int b)
    {
        node *newNodeList = new node(b);
        if (head[a] == nullptr) // it will check that vertix is existed or not in vector of node
        {
            node *newNode = new node(a);
            head[a] = newNode;
        }
        newNodeList->next = head[a]->next; // it will insert it into from head, so it is constant time operation
        head[a]->next = newNodeList;
    }
    void display()
    {
        if (head.empty())
            return;
        for (int i = 0; i < head.size(); i++)
        {
            node *current = head[i]->next;
            cout << "vertex " << i << " ";
            while (current != nullptr)
            {
                cout << current->data << "->";
                current = current->next;
            }
            cout << "NULL" << endl;
        }
    }
    void bfs(int start)
    {
        vector<bool> visited(head.size(), false);
        queue q;
        visited[start] = true;
        q.enqeue(start);
        while (!q.isEmpty())
        {
            int x = q.deqeue();
            cout << x << endl;

            node *current = nullptr;
            if (head[x] != nullptr)
                current = head[x]->next;
            while (current != nullptr)
            {
                if (!visited[current->data])
                {
                    q.enqeue(current->data);
                    visited[current->data] = true;
                }
                current = current->next;
            }
        }
    }
    void dfs(int x, vector<bool> &visited)
    {
        visited[x] = true;
        cout << x << " ";

        node *current = nullptr;
        if (head[x] != nullptr)
        {
            current = head[x]->next;
        }
        while (current != nullptr)
        {
            if (!visited[current->data])
            {
                dfs(current->data, visited);
            }
            current = current->next;
        }
    }
};
int main()
{

    return 0;
}