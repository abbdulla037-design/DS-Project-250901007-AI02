#include <iostream>
#include "Transaction.cpp"
#include "LinkedList.cpp"
#include "DatasetGenerator.cpp"
using namespace std;


int main()
{
    LinkedList list;

    int choice;
    int searchID;

    Transaction t;

    do
    {
        cout << "\n\n====================================";
        cout << "\n DUPLICATE TRANSACTION DETECTION";
        cout << "\n====================================";
        cout << "\n1. Insert Transaction";
        cout << "\n2. Search Transaction";
        cout << "\n3. Delete Transaction";
        cout << "\n4. Display Transactions";
        cout << "\n5. Generate Dataset";
        cout << "\n6. Load Dataset";
        cout << "\n0. Exit";
        cout << "\nEnter choice: ";

        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter Transaction ID: ";
            cin >> t.transactionID;

            cout << "Enter Customer ID: ";
            cin >> t.customerID;

            cout << "Enter Amount: ";
            cin >> t.amount;

            cout << "Enter Status: ";
            cin >> t.status;

            cout << "Enter Date: ";
            cin >> t.date;

            if (list.insert(t))
                cout << "\nTransaction inserted successfully.";
            else
                cout << "\nDuplicate transaction detected!";
            break;

        case 2:
            cout << "Enter Transaction ID to search: ";
            cin >> searchID;

            if (list.search(searchID))
                cout << "\nTransaction found.";
            else
                cout << "\nTransaction not found.";
            break;

        case 3:
            cout << "Enter Transaction ID to delete: ";
            cin >> searchID;

            if (list.remove(searchID))
                cout << "\nTransaction deleted.";
            else
                cout << "\nTransaction not found.";
            break;

        case 4:
            list.display();
            break;

        case 5:
            generateDataset("../datasets/transactions.csv", 100000);
            break;

        case 6:
            cout << "\nLoading dataset...";

            cout << "\nRecords loaded: "
                 << loadDataset("../datasets/transactions.csv", list);
            break;

        case 0:
            cout << "\nExiting system...";
            break;

        default:
            cout << "\nInvalid choice!";
        }

    } while (choice != 0);

    return 0;
}
