#pragma once
#include <iostream>
#include <string>
using namespace std;

struct Transaction
{
    int transactionID;
    int customerID;
    double amount;
    string status;
    string date;
};

void displayTransaction(Transaction t)
{
    cout << "\nTransaction ID: " << t.transactionID << endl;
    cout << "Customer ID: " << t.customerID << endl;
    cout << "Amount: " << t.amount << endl;
    cout << "Status: " << t.status << endl;
    cout << "Date: " << t.date << endl;
}