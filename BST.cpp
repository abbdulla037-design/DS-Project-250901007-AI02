
#pragma once

#include <iostream>
#include "Transaction.cpp"
using namespace std;

struct BSTNode
{
    Transaction data;
    BSTNode* left;
    BSTNode* right;
};

class BST
{
private:
    BSTNode* root;

    BSTNode* insertNode(BSTNode* node, Transaction t, bool& inserted)
    {
        if (node == NULL)
        {
            BSTNode* newNode = new BSTNode;
            newNode->data = t;
            newNode->left = NULL;
            newNode->right = NULL;
            inserted = true;
            return newNode;
        }

        if (t.transactionID < node->data.transactionID)
            node->left = insertNode(node->left, t, inserted);

        else if (t.transactionID > node->data.transactionID)
            node->right = insertNode(node->right, t, inserted);

        return node;
    }

    bool searchNode(BSTNode* node, int id)
    {
        if (node == NULL)
            return false;

        if (node->data.transactionID == id)
            return true;

        if (id < node->data.transactionID)
            return searchNode(node->left, id);

        return searchNode(node->right, id);
    }

    int countDuplicates(BSTNode* node, BST& secondTree)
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

    void destroyTree(BSTNode* node)
    {
        if (node == NULL)
            return;

        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }

public:
    BST()
    {
        root = NULL;
    }

    ~BST()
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

    int detectDuplicates(BST& secondTree)
    {
        return countDuplicates(root, secondTree);
    }
};
