#pragma once
#include <iostream>
#include <fstream>
using namespace std;

template <typename object>
struct treeNode
{
    object data;
    treeNode<object> *left;
    treeNode<object> *right;

    treeNode(const object &value)
    {
        data = value;
        this->left = nullptr;
        this->right = nullptr;
    }
};

template <typename object>
class tree
{
public:
    treeNode<object> *root = nullptr;

    bool checkDuplicate(int no)
    {
        treeNode<object> *current = root;
        while (current != nullptr)
        {
            if (no < current->data.flightID)
            {
                current = current->left;
            }
            else if (no > current->data.flightID)
            {
                current = current->right;
            }
            else
            {
                return false; // it mean found so return false
            }
        }
        return true;
    }
    void insert(const object &node)
    {
        treeNode<object> *newNode = new treeNode<object>(node); // imp step, we can't give node(reference) to the *, so, i creatred the newNode* and then assign
        if (root == nullptr)
        {
            root = newNode;
            return;
        }
        treeNode<object> *current = root;
        treeNode<object> *previous = nullptr;
        while (current != nullptr)
        {
            previous = current;
            if (node.flightID < current->data.flightID)
                current = current->left;

            else if (node.flightID > current->data.flightID)
                current = current->right;
            else
            {
                cout << "Already Exist\n";
                delete newNode;
                return;
            }
        }
        if (node.flightID > previous->data.flightID)
            previous->right = newNode;
        else
            previous->left = newNode;
    }
    void displayInorder(treeNode<object> *current)
    {
        if (current == nullptr)
        {
            return;
        }

        displayInorder(current->left);
        header();
        cout << "FlightId:\t\t" << current->data.flightID << "\n";
        line();
        cout << "Source:\t\t" << current->data.source << "\n";
        line();
        cout << "Destination:\t\t" << current->data.destination << "\n";
        line();
        current->data.DisplayRecordFlightTime();
        cout << "AirLine:\t\t" << current->data.airLine << "\n";
        line();
        cout << "Status:\t\t" << current->data.status << "\n";
        line();
        cout << "Price:\t\t" << current->data.flightRecordPrice << "\n";
        lineEnd();

        displayInorder(current->right);
    }
    void displayInorder()
    {
        displayInorder(root);
    }

    void header()
    {
        cout << "==============================================================\n";
    }
    void line()
    {
        cout << "--------------------------------------------------------------\n";
    }
    void lineEnd()
    {
        cout << "______________________________________________________________\n";
    }

    treeNode<object> *searchFlight(int flightNo)
    {
        treeNode<object> *current = root;
        while (current != nullptr)
        {
            if (flightNo < current->data.flightID)
            {
                current = current->left;
            }
            else if (flightNo > current->data.flightID)
            {
                current = current->right;
            }
            else
            {
                return current; // it mean found
            }
        }
        return nullptr;
    }
};