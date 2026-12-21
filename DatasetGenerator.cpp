
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include "LinkedList.cpp"
#include <sstream>
#include <chrono>
using namespace std;

void generateDataset(string filename, int totalRecords)
{
    ofstream file(filename);

    if (!file)
    {
        cout << "Unable to create dataset file.\n";
        return;
    }

    srand(time(0));

    file << "TransactionID,CustomerID,Amount,Status,Date\n";

    string statuses[] = {"Successful", "Pending", "Failed"};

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

    cout << "\nDataset generated successfully!";
    cout << "\nTotal records: " << totalRecords;
}

int loadDataset(string filename, LinkedList& list)
{
    ifstream file(filename);

    if (!file)
    {
        cout << "\nUnable to open dataset file.\n";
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
        getline(ss, date, ',');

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

    cout << "\n\nDataset loaded successfully!";
    cout << "\nTotal records loaded: " << count;
    cout << "\nLoading time: " << timeTaken << " ms";

    return count;
}
