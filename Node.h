#ifndef NODE_H
#define NODE_H

#include "Book.h"

struct Node
{
    Book data;
    Node *left;
    Node *right;

    Node(Book b) : data(b), left(nullptr), right(nullptr) {}
};

#endif
