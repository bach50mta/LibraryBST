#ifndef BST_H
#define BST_H

#include <iostream>
#include <queue>
#include <map>
#include <vector>
#include "Node.h"

using namespace std;

class BST
{
private:
    Node *root;
    vector<Book> insertionList;
    Node *insert(Node *root, Book b);
    Node *searchByID(Node *root, string id);
    void searchByTitle(Node *root, string title);

    Node *deleteByCopying(Node *root, string id);
    Node *deleteByMerging(Node *root, string id);

    Node *findMax(Node *root);

    void inorder(Node *root);
    void levelOrder(Node *root);

    int countBooks(Node *root);
    void countByYear(Node *root, map<int, int> &mp);

    Node *rotateLeft(Node *root);
    Node *rotateRight(Node *root);
    Node *rotateLeftRight(Node *root);
    Node *rotateRightLeft(Node *root);

public:
    BST();
    void insert(Book b);
    void searchByID(string id);
    void searchByTitle(string title);

    void deleteByCopying(string id);
    void deleteByMerging(string id);

    void update(string id);

    void inorder();
    void displayInsertionOrder();
    void displayReverseInsertionOrder();
    void levelOrder();

    void rotateLeftAtRoot();
    void rotateRightAtRoot();
    void rotateLeftRightAtRoot();
    void rotateRightLeftAtRoot();

    void showTotalBooks();
    void showBooksPerYear();
};

#endif
