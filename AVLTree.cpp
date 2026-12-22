
#pragma once

#include <iostream>
#include "Transaction.cpp"
using namespace std;

struct AVLNode
{
    Transaction data;
    AVLNode* left;
    AVLNode* right;
    int height;
};

class AVLTree
{
private:
    AVLNode* root;

    int getHeight(AVLNode* node)
    {
        if (node == NULL)
            return 0;

        return node->height;
    }

    int getBalance(AVLNode* node)
    {
        if (node == NULL)
            return 0;

        return getHeight(node->left) - getHeight(node->right);
    }

    int max(int a, int b)
    {
        return (a > b) ? a : b;
    }

    AVLNode* rightRotate(AVLNode* y)
    {
        AVLNode* x = y->left;
        AVLNode* temp = x->right;

        x->right = y;
        y->left = temp;

        y->height = 1 + max(getHeight(y->left), getHeight(y->right));
        x->height = 1 + max(getHeight(x->left), getHeight(x->right));

        return x;
    }

    AVLNode* leftRotate(AVLNode* x)
    {
        AVLNode* y = x->right;
        AVLNode* temp = y->left;

        y->left = x;
        x->right = temp;

        x->height = 1 + max(getHeight(x->left), getHeight(x->right));
        y->height = 1 + max(getHeight(y->left), getHeight(y->right));

        return y;
    }

    AVLNode* insertNode(AVLNode* node, Transaction t, bool& inserted)
    {
        if (node == NULL)
        {
            AVLNode* newNode = new AVLNode;
            newNode->data = t;
            newNode->left = NULL;
            newNode->right = NULL;
            newNode->height = 1;
            inserted = true;
            return newNode;
        }

        if (t.transactionID < node->data.transactionID)
            node->left = insertNode(node->left, t, inserted);

        else if (t.transactionID > node->data.transactionID)
            node->right = insertNode(node->right, t, inserted);

        else
            return node;

        node->height = 1 + max(getHeight(node->left), getHeight(node->right));

        int balance = getBalance(node);

        if (balance > 1 && t.transactionID < node->left->data.transactionID)
            return rightRotate(node);

        if (balance < -1 && t.transactionID > node->right->data.transactionID)
            return leftRotate(node);

        if (balance > 1 && t.transactionID > node->left->data.transactionID)
        {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        if (balance < -1 && t.transactionID < node->right->data.transactionID)
        {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    bool searchNode(AVLNode* node, int id)
    {
        if (node == NULL)
            return false;

        if (node->data.transactionID == id)
            return true;

        if (id < node->data.transactionID)
            return searchNode(node->left, id);

        return searchNode(node->right, id);
    }

    int countDuplicates(AVLNode* node, AVLTree& secondTree)
    {
        if (node == NULL)
            return 0;

        int count = 0;

        if (secondTree.search(node->data.transactionID))
            count++;

        count += countDuplicates(node->left, secondTree);
        count += countDuplicates(node->right, secondTree);

        return count;
    }

    void destroyTree(AVLNode* node)
    {
        if (node == NULL)
            return;

        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }

public:
    AVLTree()
    {
        root = NULL;
    }

    ~AVLTree()
    {
        destroyTree(root);
    }

    bool insert(Transaction t)
    {
        bool inserted = false;
        root = insertNode(root, t, inserted);
        return inserted;
    }

    bool search(int id)
    {
        return searchNode(root, id);
    }

    int detectDuplicates(AVLTree& secondTree)
    {
        return countDuplicates(root, secondTree);
    }
};
