
#pragma once

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <chrono>
#include <vector>
#include <algorithm>
#include <random>

#include "LinkedList.cpp"
#include "BST.cpp"
#include "AVLTree.cpp"

using namespace std;

bool fileExists(string filename)
{
    ifstream file(filename);
    return file.good();
}

bool confirmOverwrite(string filename)
{
    if (!fileExists(filename))
        return true;

    int choice;

    cout << "\nDataset already exists: " << filename;
    cout << "\n1. Overwrite existing dataset";
    cout << "\n2. Keep existing dataset";
    cout << "\n0. Cancel";
    cout << "\nEnter choice: ";
    cin >> choice;

    return choice == 1;
}

void generateDataset(string filename)
{
    int totalRecords;

    cout << "\nEnter number of records to generate: ";
    cin >> totalRecords;

    if (totalRecords <= 0)
    {
        cout << "\nInvalid number of records.";
        return;
    }

    if (!confirmOverwrite(filename))
    {
        cout << "\nDataset generation cancelled.";
        return;
    }

    ofstream file(filename);

    if (!file)
    {
        cout << "\nUnable to create dataset file.";
        return;
    }

    string statuses[] = {"Successful", "Pending", "Failed"};

    file << "TransactionID,CustomerID,Amount,Status,Date\n";

    srand(time(0));

    for (int i = 0; i < totalRecords; i++)
    {
        int transactionID = 100001 + i;
        int customerID = 5001 + rand() % 10000;
        double amount = 100 + rand() % 100000;
        string status = statuses[rand() % 3];
        int day = (i % 28) + 1;

        file << transactionID << ","
             << customerID << ","
             << amount << ","
             << status << ","
             << "2026-12-" << day << "\n";
    }

    file.close();

    cout << "\nOriginal dataset generated successfully!";
    cout << "\nTotal records: " << totalRecords;
}

void generateSecondDataset(string filename)
{
    int totalRecords;

    cout << "\nEnter number of records to generate: ";
    cin >> totalRecords;

    if (totalRecords <= 0)
    {
        cout << "\nInvalid number of records.";
        return;
    }

    if (!confirmOverwrite(filename))
    {
        cout << "\nSecond dataset generation cancelled.";
        return;
    }

    ofstream file(filename);

    if (!file)
    {
        cout << "\nUnable to create second dataset.";
        return;
    }

    string statuses[] = {"Successful", "Pending", "Failed"};

    file << "TransactionID,CustomerID,Amount,Status,Date\n";

    srand(time(0) + 100);

    int duplicateCount = totalRecords / 2;

    for (int i = 0; i < totalRecords; i++)
    {
        int transactionID;

        if (i < duplicateCount)
            transactionID = 100001 + i;
        else
            transactionID = 200001 + (i - duplicateCount);

        int customerID = 5001 + rand() % 10000;
        double amount = 100 + rand() % 100000;
        string status = statuses[rand() % 3];
        int day = (i % 28) + 1;

        file << transactionID << ","
             << customerID << ","
             << amount << ","
             << status << ","
             << "2026-12-" << day << "\n";
    }

    file.close();

    cout << "\nSecond dataset generated successfully!";
    cout << "\nTotal records: " << totalRecords;
    cout << "\nExpected duplicate IDs: " << duplicateCount;
}

int loadDataset(string filename, LinkedList& list)
{
    ifstream file(filename);

    if (!file)
    {
        cout << "\nUnable to open dataset file.";
        return -1;
    }

    string line;
    getline(file, line);

    int count = 0;

    auto start = chrono::high_resolution_clock::now();

    while (getline(file, line))
    {
        stringstream ss(line);
        string transactionID, customerID, amount, status, date;

        getline(ss, transactionID, ',');
        getline(ss, customerID, ',');
        getline(ss, amount, ',');
        getline(ss, status, ',');
        getline(ss, date);

        Transaction t;

        t.transactionID = stoi(transactionID);
        t.customerID = stoi(customerID);
        t.amount = stod(amount);
        t.status = status;
        t.date = date;

        list.insertKnownUnique(t);
        count++;
    }

    auto end = chrono::high_resolution_clock::now();

    file.close();

    double timeTaken =
        chrono::duration<double, milli>(end - start).count();

    cout << "\nDataset loaded successfully!";
    cout << "\nTotal records loaded: " << count;
    cout << "\nLoading time: " << timeTaken << " ms";

    return count;
}

int loadDataset(string filename, BST& tree)
{
    ifstream file(filename);

    if (!file)
    {
        cout << "\nUnable to open dataset file.";
        return -1;
    }

    string line;
    getline(file, line);

    vector<Transaction> records;

    while (getline(file, line))
    {
        stringstream ss(line);
        string transactionID, customerID, amount, status, date;

        getline(ss, transactionID, ',');
        getline(ss, customerID, ',');
        getline(ss, amount, ',');
        getline(ss, status, ',');
        getline(ss, date);

        Transaction t;

        t.transactionID = stoi(transactionID);
        t.customerID = stoi(customerID);
        t.amount = stod(amount);
        t.status = status;
        t.date = date;

        records.push_back(t);
    }

    file.close();

    shuffle(records.begin(), records.end(),
            default_random_engine(random_device{}()));

    auto start = chrono::high_resolution_clock::now();

    for (int i = 0; i < records.size(); i++)
        tree.insert(records[i]);

    auto end = chrono::high_resolution_clock::now();

    double timeTaken =
        chrono::duration<double, milli>(end - start).count();

    cout << "\nDataset loaded into BST successfully!";
    cout << "\nTotal records loaded: " << records.size();
    cout << "\nBST insertion time: " << timeTaken << " ms";

    return records.size();
}

int loadDataset(string filename, AVLTree& tree)
{
    ifstream file(filename);

    if (!file)
    {
        cout << "\nUnable to open dataset file.";
        return -1;
    }

    string line;
    getline(file, line);

    vector<Transaction> records;

    while (getline(file, line))
    {
        stringstream ss(line);
        string transactionID, customerID, amount, status, date;

        getline(ss, transactionID, ',');
        getline(ss, customerID, ',');
        getline(ss, amount, ',');
        getline(ss, status, ',');
        getline(ss, date);

        Transaction t;

        t.transactionID = stoi(transactionID);
        t.customerID = stoi(customerID);
        t.amount = stod(amount);
        t.status = status;
        t.date = date;

        records.push_back(t);
    }

    file.close();

    shuffle(records.begin(), records.end(),
            default_random_engine(random_device{}()));

    auto start = chrono::high_resolution_clock::now();

    for (int i = 0; i < records.size(); i++)
        tree.insert(records[i]);

    auto end = chrono::high_resolution_clock::now();

    double timeTaken =
        chrono::duration<double, milli>(end - start).count();

    cout << "\nDataset loaded into AVL Tree successfully!";
    cout << "\nTotal records loaded: " << records.size();
    cout << "\nAVL insertion time: " << timeTaken << " ms";

    return records.size();
}
