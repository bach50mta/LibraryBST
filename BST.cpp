#include "BST.h"

BST::BST()
{
    root = nullptr;
}

string toLowerCase(string s)
{
    for (char &c : s)
        c = tolower(c);
    return s;
}

//  INSERT
Node *BST::insert(Node *root, Book b)
{
    if (!root)
        return new Node(b);
    if (b.id < root->data.id)
        root->left = insert(root->left, b);
    else if (b.id > root->data.id)
        root->right = insert(root->right, b);
    return root;
}

void BST::insert(Book b)
{
    root = insert(root, b);
    insertionList.push_back(b);
}

//  SEARCH
Node *BST::searchByID(Node *root, string id)
{
    if (!root || root->data.id == id)
        return root;
    if (id < root->data.id)
        return searchByID(root->left, id);
    return searchByID(root->right, id);
}

void BST::searchByID(string id)
{
    Node *p = searchByID(root, id);
    if (!p)
        cout << "Not found\n";
    else
        cout << root->data.id << " | " << root->data.title << " | "
             << root->data.author << " | " << root->data.year << '\n';
}

void BST::searchByTitle(Node *root, string title)
{
    if (!root)
        return;

    string query = toLowerCase(title);
    string current = toLowerCase(root->data.title);

    searchByTitle(root->left, title);

    if (root->data.title.find(title) != string::npos)
    {
        cout << root->data.id << " | " << root->data.title << " | "
             << root->data.author << " | " << root->data.year << '\n';
    }

    searchByTitle(root->right, title);
}

void BST::searchByTitle(string title)
{
    searchByTitle(root, title);
}

//  DELETE BY COPYING
Node *BST::findMax(Node *root)
{
    while (root->right)
        root = root->right;
    return root;
}

Node *BST::deleteByCopying(Node *root, string id)
{
    if (!root)
        return nullptr;

    if (id < root->data.id)
        root->left = deleteByCopying(root->left, id);
    else if (id > root->data.id)
        root->right = deleteByCopying(root->right, id);
    else
    {
        if (!root->left)
        {
            Node *temp = root->right;
            delete root;
            return temp;
        }
        if (!root->right)
        {
            Node *temp = root->left;
            delete root;
            return temp;
        }
        Node *maxLeft = findMax(root->left);
        root->data = maxLeft->data;
        root->left = deleteByCopying(root->left, maxLeft->data.id);
    }
    return root;
}

void BST::deleteByCopying(string id)
{
    root = deleteByCopying(root, id);
}

//  DELETE BY MERGING
Node *BST::deleteByMerging(Node *root, string id)
{
    if (!root)
        return nullptr;

    if (id < root->data.id)
        root->left = deleteByMerging(root->left, id);
    else if (id > root->data.id)
        root->right = deleteByMerging(root->right, id);
    else
    {
        Node *temp = root;
        if (!root->left)
            root = root->right;
        else if (!root->right)
            root = root->left;
        else
        {
            Node *p = root->left;
            while (p->right)
                p = p->right;
            p->right = root->right;
            root = root->left;
        }
        delete temp;
    }
    return root;
}

void BST::deleteByMerging(string id)
{
    root = deleteByMerging(root, id);
}

//  UPDATE
void BST::update(string id)
{
    Node *p = searchByID(root, id);
    if (!p)
    {
        cout << "Not found\n";
        return;
    }
    cout << "New title: ";
    cin.ignore();
    getline(cin, p->data.title);
    cout << "New author: ";
    getline(cin, p->data.author);
    cout << "New year: ";
    cin >> p->data.year;
}

//  TRAVERSALS
void BST::inorder(Node *root)
{
    if (!root)
        return;
    inorder(root->left);
    cout << root->data.id << " | " << root->data.title << " | "
         << root->data.author << " | " << root->data.year << '\n';
    inorder(root->right);
}

void BST::displayInsertionOrder()
{
    for (auto &b : insertionList)
    {
        cout << b.id << " | " << b.title << " | "
             << b.author << " | " << b.year << '\n';
    }
}

void BST::displayReverseInsertionOrder()
{
    for (int i = insertionList.size() - 1; i >= 0; i--)
    {
        Book &b = insertionList[i];
        cout << b.id << " | " << b.title << " | "
             << b.author << " | " << b.year << '\n';
    }
}

void BST::levelOrder(Node *root)
{
    if (!root)
        return;
    queue<Node *> q;
    q.push(root);
    while (!q.empty())
    {
        Node *p = q.front();
        q.pop();
        cout << p->data.id << endl;
        if (p->left)
            q.push(p->left);
        if (p->right)
            q.push(p->right);
    }
}

void BST::inorder() { inorder(root); }
void BST::levelOrder() { levelOrder(root); }

//  ROTATIONS AT ROOT
Node *BST::rotateLeft(Node *x)
{
    if (!x || !x->right)
        return x;
    Node *y = x->right;
    x->right = y->left;
    y->left = x;
    return y;
}

Node *BST::rotateRight(Node *y)
{
    if (!y || !y->left)
        return y;
    Node *x = y->left;
    y->left = x->right;
    x->right = y;
    return x;
}

Node *BST::rotateLeftRight(Node *root)
{
    root->left = rotateLeft(root->left);
    return rotateRight(root);
}

Node *BST::rotateRightLeft(Node *root)
{
    root->right = rotateRight(root->right);
    return rotateLeft(root);
}

void BST::rotateLeftAtRoot()
{
    root = rotateLeft(root);
}

void BST::rotateRightAtRoot()
{
    root = rotateRight(root);
}

void BST::rotateLeftRightAtRoot()
{
    root = rotateLeftRight(root);
}

void BST::rotateRightLeftAtRoot()
{
    root = rotateRightLeft(root);
}

//  STATISTICS
int BST::countBooks(Node *root)
{
    if (!root)
        return 0;
    return 1 + countBooks(root->left) + countBooks(root->right);
}

void BST::showTotalBooks()
{
    cout << "Total books: " << countBooks(root) << endl;
}

void BST::countByYear(Node *root, map<int, int> &mp)
{
    if (!root)
        return;
    mp[root->data.year]++;
    countByYear(root->left, mp);
    countByYear(root->right, mp);
}

void BST::showBooksPerYear()
{
    map<int, int> mp;
    countByYear(root, mp);

    for (auto &p : mp)
    {
        cout << p.first << ": " << p.second << " books\n";
    }
}
