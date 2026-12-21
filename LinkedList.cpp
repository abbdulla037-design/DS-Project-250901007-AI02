
#pragma once

#include <iostream>
#include "Transaction.cpp"
using namespace std;

struct ListNode
{
    Transaction data;
    ListNode* next;
};

class LinkedList
{
private:
    ListNode* head;
    ListNode* tail;

public:
~LinkedList()
{
    ListNode* temp;

    while (head != NULL)
    {
        temp = head;
        head = head->next;
        delete temp;
    }

    tail = NULL;
}
    LinkedList()
    {
        head = NULL;
        tail = NULL;
    }

    bool search(int id)
    {
        ListNode* temp = head;

        while (temp != NULL)
        {
            if (temp->data.transactionID == id)
                return true;

            temp = temp->next;
        }

        return false;
    }

    bool insert(Transaction t)
    {
        if (search(t.transactionID))
            return false;

        insertKnownUnique(t);
        return true;
    }

    void insertKnownUnique(Transaction t)
    {
        ListNode* newNode = new ListNode;

        newNode->data = t;
        newNode->next = NULL;

        if (head == NULL)
        {
            head = newNode;
            tail = newNode;
        }
        else
        {
            tail->next = newNode;
            tail = newNode;
        }
    }

    bool remove(int id)
    {
        ListNode* temp = head;
        ListNode* previous = NULL;

        while (temp != NULL)
        {
            if (temp->data.transactionID == id)
            {
                if (previous == NULL)
                    head = temp->next;
                else
                    previous->next = temp->next;

                if (temp == tail)
                    tail = previous;

                delete temp;
                return true;
            }

            previous = temp;
            temp = temp->next;
        }

        return false;
    }

    void display()
    {
        ListNode* temp = head;

        if (temp == NULL)
        {
            cout << "No transactions found.\n";
            return;
        }

        while (temp != NULL)
        {
            displayTransaction(temp->data);
            temp = temp->next;
        }
    }
    int detectDuplicates(LinkedList& secondList)
{
    int duplicates = 0;

    ListNode* current = secondList.head;

    while (current != NULL)
    {
        if (search(current->data.transactionID))
        {
            duplicates++;
            cout << "\nDuplicate Transaction ID: "
                 << current->data.transactionID;
        }

        current = current->next;
    }

    return duplicates;
}
};
