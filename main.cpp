#include <iostream>
#include "BST.h"

using namespace std;

int main()
{
    BST tree;
    int choice;

    while (true)
    {
        cout << "\n===== LIBRARY MANAGEMENT =====\n";
        cout << "1. Add new book\n";
        cout << "2. Delete book (copying)\n";
        cout << "3. Delete book (merging)\n";
        cout << "4. Search book by ID\n";
        cout << "5. Search book by title\n";
        cout << "6. Update book info\n";
        cout << "7. Display books (in-order)\n";
        cout << "8. Display books (pre-order)\n";
        cout << "9. Display books (post-order)\n";
        cout << "10. Display books (level-order)\n";
        cout << "11. Rotate left at root\n";
        cout << "12. Rotate right at root\n";
        cout << "13. Show total books\n";
        cout << "14. Books per year\n";
        cout << "0. Exit\n";
        cout << "Your choice: ";
        cin >> choice;

        if (choice == 0)
            break;

        string id, title;
        Book b;

        switch (choice)
        {
        case 1:
            cout << "Enter ID: ";
            cin >> b.id;
            cin.ignore();
            cout << "Enter title: ";
            getline(cin, b.title);
            cout << "Enter author: ";
            getline(cin, b.author);
            cout << "Enter year: ";
            cin >> b.year;
            tree.insert(b);
            break;

        case 2:
            cout << "Enter ID: ";
            cin >> id;
            tree.deleteByCopying(id);
            break;

        case 3:
            cout << "Enter ID: ";
            cin >> id;
            tree.deleteByMerging(id);
            break;

        case 4:
            cout << "Enter ID: ";
            cin >> id;
            tree.searchByID(id);
            break;

        case 5:
            cout << "Enter title: ";
            cin.ignore();
            getline(cin, title);
            tree.searchByTitle(title);
            break;

        case 6:
            cout << "Enter ID: ";
            cin >> id;
            tree.update(id);
            break;

        case 7:
            tree.inorder();
            break;
        case 8:
            tree.displayInsertionOrder();
            break;
        case 9:
            tree.displayReverseInsertionOrder();
            break;

        case 10:
            tree.levelOrder();
            break;

        case 11:
            tree.rotateLeftAtRoot();
            break;
        case 12:
            tree.rotateRightAtRoot();
            break;

        case 13:
            tree.showTotalBooks();
            break;
        case 14:
            tree.showBooksPerYear();
            break;
        }
    }

    return 0;
}
