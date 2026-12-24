#include <iostream>
#include <vector>
using namespace std;

struct node
{
    int val;
    int priority;

    node(int value, int priority) : val(value), priority(priority)
    {
    }
    node() {}
};
class heap
{
private:
    vector<node> array;

public:
    heap()
    {
    }
    node *root = nullptr;
    void insert(int value)
    {
        node newNode(value, 1);
        array.push_back(newNode); // push it then balance it
        int i = array.size() - 1; // test start from last index
        while (i >= 0)
        {
            int parent = (i - 1) / 2; // this is parent of ith index so in condition comapre parent with ith array index
            if (array[parent].val >= array[i].val)
            {
                break;
            }
            else
            {
                swap(array[i], array[parent]);
            }
            i = parent; // bcz we will move to index of parent now
        }
        root = &array[0];
    }
    void swap(node &childData, node &rootData)
    {
        int temp = childData.val;
        childData.val = rootData.val;
        rootData.val = temp;
    }
    void display()
    {
        for (int i = 0; i < array.size(); i++)
        {
            cout << array[i].val << " ";
        }
    }
    int leftChild(int i)
    {
        return (2 * i) + 1;
    }
    int rightChild(int i)
    {
        return (2 * i) + 2;
    }
    void maxHeapifyUp(vector<node> &array, int i)
    {
        while (i >= 0)
        {
            int parent = (i - 1) / 2;
            if (array[parent].val > array[i].val)
            {
                swap(array[i], array[parent]);
                maxHeapifyUp(parent);
            }
        }
    }
    void heapifyDown(int i)
    {
        heapifyDown(array, i);
    }
    void heapifyDown(vector<node> &array, int i)
    {
        if (array.empty())
            return;
        array[i].val = array[array.size() - 1].val; // assign ith(to be deleted index) value to the firstindex
        array.pop_back();                           // now remove the last index
        maxHeapRecursive(i);
    }
    void maxHeapifyUp(int i)
    {
        maxHeapifyUp(array, i);
    }
    void deleteNodeByValue(int value)
    {
        int index = 0;
        for (int i = 0; i < array.size(); i++)
        {
            if (array[i].val == value)
            {
                index = i;
                break;
            }
        }
        heapifyDown(array, index);
    }
    void deleteNodeByIndex(int index)
    {
        heapifyDown(array, index);
    }

    void maxHeapRecursive(int i)
    {
        int size = array.size();
        if (size == 0)
            return;
        int largest = i;

        int left = (2 * i) + 1;
        int right = (2 * i) + 2;

        if (left < size && array[left].val > array[largest].val)
        {
            largest = left;
        }
        if (right < size && array[right].val > array[largest].val)
        {
            largest = right;
        }
        if (largest != i)
        {
            swap(array[largest], array[i]);
            maxHeapRecursive(largest);
        }
    }
    void minHeapRecursive(int i)
    {
        int size = array.size();
        if (size == 0)
            return;
        int smallest = i;

        int left = (2 * i) + 1;
        int right = (2 * i) + 2;

        if (left < size && array[left].val < array[smallest].val)
        {
            smallest = left;
        }
        if (right < size && array[right].val < array[smallest].val)
        {
            smallest = right;
        }
        if (smallest != i)
        {
            swap(array[smallest], array[i]);
            minHeapRecursive(smallest);
        }
    }
    void minHeap()
    {
        for (int i = ((array.size()) / 2) - 1; i >= 0; i--)
        {
            minHeapRecursive(i);
        }
    }
};
int main()
{
    heap *h = new heap();

    h->insert(20);
    h->insert(10);
    h->insert(30);
    h->insert(70);
    h->insert(5);
    h->display();

    cout << endl;
    h->maxHeapRecursive(0);
    h->display();

    cout << endl;
    h->minHeap();
    h->display();

    h->minHeap();
    cout << endl;
    h->display();

    delete h;

    return 0;
}
