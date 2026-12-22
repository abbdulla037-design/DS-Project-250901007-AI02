
#include <iostream>
#include <chrono>
#include "Transaction.cpp"
#include "LinkedList.cpp"
#include "DatasetGenerator.cpp"
#include "BST.cpp"
#include "AVLTree.cpp"

using namespace std;

int main()
{
    LinkedList list;
    LinkedList originalList;
    LinkedList secondList;

    BST bst;
    BST originalBST;
    BST secondBST;

    AVLTree avl;
    AVLTree originalAVL;
    AVLTree secondAVL;

    bool originalLoaded = false;
    bool secondLoaded = false;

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
        cout << "\n5. Generate Original Dataset";
        cout << "\n6. Generate Second Dataset with Duplicates";
        cout << "\n7. Load Original Dataset";
        cout << "\n8. Load Second Dataset";
        cout << "\n9. Detect Duplicates using Linked List";
        cout << "\n10. Insert Transaction into BST";
        cout << "\n11. Search Transaction in BST";
        cout << "\n12. Detect Duplicates using BST";
        cout << "\n13. Detect Duplicates using AVL Tree";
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
            if (originalLoaded)
                cout << "\nRestart the program before regenerating the loaded dataset.";
            else
                generateDataset("../datasets/transactions.csv", 100000);
            break;

        case 6:
            if (secondLoaded)
                cout << "\nRestart the program before regenerating the loaded dataset.";
            else
                generateSecondDataset("../datasets/transactions2.csv", 100000);
            break;

        case 7:
            if (originalLoaded)
            {
                cout << "\nOriginal dataset is already loaded.";
            }
            else
            {
                int listCount = loadDataset("../datasets/transactions.csv", originalList);

                if (listCount >= 0)
                {
                    int bstCount = loadDataset("../datasets/transactions.csv", originalBST);

                    if (bstCount >= 0)
                    {
                        int avlCount = loadDataset("../datasets/transactions.csv", originalAVL);

                        if (avlCount >= 0)
                        {
                            originalLoaded = true;
                            cout << "\nOriginal dataset loaded into all three structures.";
                        }
                    }
                }
            }
            break;

        case 8:
            if (secondLoaded)
            {
                cout << "\nSecond dataset is already loaded.";
            }
            else
            {
                int listCount = loadDataset("../datasets/transactions2.csv", secondList);

                if (listCount >= 0)
                {
                    int bstCount = loadDataset("../datasets/transactions2.csv", secondBST);

                    if (bstCount >= 0)
                    {
                        int avlCount = loadDataset("../datasets/transactions2.csv", secondAVL);

                        if (avlCount >= 0)
                        {
                            secondLoaded = true;
                            cout << "\nSecond dataset loaded into all three structures.";
                        }
                    }
                }
            }
            break;

        case 9:
        {
            if (!originalLoaded || !secondLoaded)
            {
                cout << "\nPlease load both datasets first.";
                break;
            }

            cout << "\nChecking for duplicate transactions using Linked List...";

            auto start = chrono::high_resolution_clock::now();

            int duplicates = originalList.detectDuplicates(secondList);

            auto end = chrono::high_resolution_clock::now();

            double timeTaken = chrono::duration<double, milli>(end - start).count();

            cout << "\n\nTotal duplicate transactions found: " << duplicates;
            cout << "\nDetection time: " << timeTaken << " ms";

            break;
        }

        case 10:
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

            if (bst.insert(t))
                cout << "\nTransaction inserted into BST.";
            else
                cout << "\nDuplicate transaction ID!";
            break;

        case 11:
            cout << "Enter Transaction ID to search: ";
            cin >> searchID;

            if (bst.search(searchID))
                cout << "\nTransaction found in BST.";
            else
                cout << "\nTransaction not found in BST.";
            break;

        case 12:
        {
            if (!originalLoaded || !secondLoaded)
            {
                cout << "\nPlease load both datasets first.";
                break;
            }

            cout << "\nChecking for duplicate transactions using BST...";

            auto start = chrono::high_resolution_clock::now();

            int duplicates = originalBST.detectDuplicates(secondBST);

            auto end = chrono::high_resolution_clock::now();

            double timeTaken = chrono::duration<double, milli>(end - start).count();

            cout << "\n\nTotal duplicate transactions found: " << duplicates;
            cout << "\nDetection time: " << timeTaken << " ms";

            break;
        }

        case 13:
        {
            if (!originalLoaded || !secondLoaded)
            {
                cout << "\nPlease load both datasets first.";
                break;
            }

            cout << "\nChecking for duplicate transactions using AVL Tree...";

            auto start = chrono::high_resolution_clock::now();

            int duplicates = originalAVL.detectDuplicates(secondAVL);

            auto end = chrono::high_resolution_clock::now();

            double timeTaken = chrono::duration<double, milli>(end - start).count();

            cout << "\n\nTotal duplicate transactions found: " << duplicates;
            cout << "\nDetection time: " << timeTaken << " ms";

            break;
        }

        case 0:
            cout << "\nExiting system...";
            break;

        default:
            cout << "\nInvalid choice!";
        }

    } while (choice != 0);

    return 0;
}
