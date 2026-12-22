#include <iostream>
using namespace std;

struct Node {
    Node(int x) {
        data = x;
        left = right = nullptr;
        height = 1;
    }

  private:
    int data;
    Node* left;
    Node* right;
    int height;
    friend class AVL;
};

class AVL {
    Node* root = nullptr;
    int height(Node* node);
    int getBalance(Node* node);
    Node* leftRotate(Node* y);
    Node* rightRotate(Node* x);
    Node* insertNode(Node* node, int x);
    bool searchNode(Node* node, int x) const;
    void destroy(Node* node);

  public:
    void insert(int x) { root = insertNode(root, x); }
    void search(int x) const;
    ~AVL();
};

int AVL::height(Node* node) {
    if (!node)
        return 0;
    return node->height;
}

int AVL::getBalance(Node* node) {
    if (!node)
        return 0;
    return height(node->left) - height(node->right);
}

Node* AVL::rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;
    x->right = y;
    y->left = T2;
    y->height = 1 + max(height(y->left), height(y->right));
    x->height = 1 + max(height(x->left), height(x->right));

    return x;
}

Node* AVL::leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = 1 + max(height(x->left), height(x->right));
    y->height = 1 + max(height(y->left), height(y->right));
    return y;
}

Node* AVL::insertNode(Node* node, int x) {
    if (!node)
        return new Node(x);
    if (x < node->data)
        node->left = insertNode(node->left, x);
    else if (x > node->data)
        node->right = insertNode(node->right, x);
    else
        return node;
    node->height = 1 + max(height(node->left), height(node->right));
    int balance = getBalance(node);
    if (balance > 1 && x < node->left->data)
        return rightRotate(node);
    if (balance < -1 && x > node->right->data)
        return leftRotate(node);
    if (balance > 1 && x > node->left->data) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    if (balance < -1 && x < node->right->data) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }
    return node;
}

bool AVL::searchNode(Node* node, int x) const{
    if (!node)
        return false;

    if (node->data == x)
        return true;

    if (x < node->data)
        return searchNode(node->left, x);

    return searchNode(node->right, x);
}

void AVL::search(int x) const{
    if (searchNode(root, x))
        cout << x << " found in AVL Tree.\n";
    else
        cout << x << " not found in AVL Tree.\n";
}

void AVL::destroy(Node* node) {
    if (!node)
        return;

    destroy(node->left);
    destroy(node->right);

    delete node;
}

AVL::~AVL() { destroy(root); }

int main() {
    AVL tree;
    tree.insert(10);
    tree.insert(20);
    tree.insert(30);
    tree.insert(40);
    tree.insert(50);
    tree.insert(25);
    tree.search(25);
    tree.search(50);
    tree.search(100);

    return 0;
}