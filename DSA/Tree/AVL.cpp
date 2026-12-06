#include <iostream>
#include <vector>

using namespace std;

template <typename object>
struct avlNode
{
    object val;
    avlNode<object> *left;
    avlNode<object> *right;

    avlNode(object value) : val(value), left(nullptr), right(nullptr) {}
};

template <typename object>
class AVL
{
public:
    avlNode<int> *root = nullptr;

    int getHeight(avlNode<object> *node)
    {
        if (node == nullptr)
            return 0;
        int leftHeight = getHeight(node->left);
        int rightHeight = getHeight(node->right);
        return 1 + max(leftHeight, rightHeight); // i wanna add 1 node bcz that node will counted as height of that node and add +1 mean that node
    }

    avlNode<int> *insertNode(avlNode<int> *root, object value)
    {
        if (root == nullptr)
            return new avlNode(value);
        else if (value < root->val)
        {
            root->left = insertNode(root->left, value);
            newStack->insertIntoStack(root->left);
        }
        else if (value > root->val)
        {
            root->right = insertNode(root->right, value);
            newStack->insertIntoStack(root->right)
        }
        return root;
    }
    avlNode<object> *maxNode(avlNode<object> *root)
    {
        if (root == nullptr)
            return nullptr;
        while (root->right != nullptr)
        {
            root = root->right;
        }
        return root;
    }
    avlNode<object> *minNode(avlNode<object> *root)
    {

        if (root == nullptr)
            return nullptr;
        while (root->left != nullptr)
        {
            root = root->left;
        }
        return root;
    }
    void displayInorder(avlNode<object> *root)
    {
        if (root == nullptr)
            return;
        displayInorder(root->left);
        cout << root->val << " ";
        displayInorder(root->right);
    }
    void displayPostorder(avlNode<object> *root)
    {
        if (root == nullptr)
            return;
        displayInorder(root->left);
        displayInorder(root->right);
        cout << root->val << " ";
    }
    void displayPreorder(avlNode<object> *root)
    {
        if (root == nullptr)
            return;
        cout << root->val << " ";
        displayInorder(root->left);
        displayInorder(root->right);
    }

    void displayPreorder()
    {
        displayPreorder(root);
    }
    void displayPostorder()
    {
        displayPostorder(root);
    }
    void displayInorder()
    {
        displayInorder(root);
    }
    int countNodes(avlNode<object> *root, int &count)
    {
        if (root == nullptr)
            return count;

        count++;
        if (root->left != nullptr)
            countNodes(root->left, count);
        if (root->right != nullptr)
            countNodes(root->right, count);

        return count;
    }
    avlNode<object> *rotateRR(avlNode<object> *node)
    {
        if (node == nullptr || node->right == nullptr)
            return node;
        avlNode<object> *newRoot = node->right;
        avlNode<object> *newLeft = newRoot->left;
        newRoot->left = node;
        node->right = newLeft;
        return newRoot;
    }
    avlNode<object> *rotateLL(avlNode<object> *node)
    {
        if (node == nullptr || node->left == nullptr)
            return node;
        avlNode<object> *newRoot = node->left;
        avlNode<object> *newRight = newRoot->right;
        newRoot->right = node;
        node->left = newRight;
        return newRoot;
    }
    avlNode<object> *rotateRL(avlNode<object> *node)
    {
        if (node == nullptr || node->right == nullptr)
            return node;
        node->right = rotateLL(node->right);
        return rotateRR(node);
    }
    avlNode<object> *rotateLR(avlNode<object> *node)
    {
        if (node == nullptr || node->left == nullptr)
            return node;

        node->left = rotateRR(node->left);
        return rotateLL(node);
    }

    avlNode<int> *insertAVLIteratively(object value)
    {

        if (root == nullptr)
            return new avlNode(value);

        insertNode(root, value);
        avlNode<object> *current = root;
        while (current != nullptr)
        {
            if (value < current->val)
            {
                if (calculateBalance(current) > 1)
                {
                    if (calculateBalance(current->left) <= 0)
                    {
                        current->left = rotateLL(current);
                    }
                    else if (calculateBalance(current->left) > 0)
                    {
                        current->left = rotateLR(current);
                    }
                }
                current = current->left;
            }
            if (value > current->val)
            {

                if (calculateBalance(current) < -1)
                {
                    if (calculateBalance(current->right) <= 0)
                    {
                        current->right = rotateRR(current);
                    }
                    else if (calculateBalance(current->right) > 0)
                    {
                        current->right = rotateRL(current);
                    }
                }
                current = current->right;
            }
        }
    }
    // Recursive AVL Insertion
    avlNode<object> *insertAVLRecursive(avlNode<object> *node, object value)
    {
        if (node == nullptr)
            return new avlNode<object>(value);

        if (value < node->val)
        {
            node->left = insertAVLRecursive(node->left, value);
        }
        else if (value > node->val)
        {
            node->right = insertAVLRecursive(node->right, value);
        }
        else
        {
            return node; // Duplicate values ignored
        }
        // now node is from parent of inserted node to the parent node
        int balance = calculateBalance(node);
        if (balance > 1)
        {
            if (calculateBalance(node->left) >= 0)
                return rotateLL(node);
            return rotateLR(node);
        }

        if (balance < -1)
        {
            if (calculateBalance(node->right) <= 0)
                return rotateRR(node);
            return rotateRL(node);
        }
        return node;
    }
    int calculateBalance(avlNode<object> *node)
    {
        if (node == nullptr)
        {
            return 0;
        }

        return getHeight(node->left) - getHeight(node->right);
    }
};
int main()
{
    AVL<int> *tree = new AVL<int>();

    tree->insertNode(tree->root, 20);
    tree->insertNode(tree->root, 30);

    tree->displayInorder();
    cout << "\nMax Node value: " << (tree->maxNode(tree->root))->val << " \n";
    cout << "Min Node value: " << (tree->minNode(tree->root))->val << " \n";
    int node = 0;

    cout << "Node count: " << tree->countNodes(tree->root, node) << " \n";

    return 0;
}