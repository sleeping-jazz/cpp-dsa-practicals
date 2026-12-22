#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int x) {
        data = x;
        left = right = nullptr;
    }
};

class BST {
    Node* root;
    Node* findMin(Node* node);
    Node* insert(Node* node, int x);
    Node* deleteNode(Node* node, int x);
    bool searchNode(Node* node, int x);
    void preorder(Node* node);
    void inorder(Node* node);
    void postorder(Node* node);
    void destroy(Node* node);

  public:
    BST() : root(nullptr) {};
    void insert(int x) { root = insert(root, x); }
    void deleteElement(int x) { root = deleteNode(root, x); }
    void search(int x);
    void display();
    ~BST();
};
Node* BST::findMin(Node* node) {
    while (node && node->left)
        node = node->left;
    return node;
}

Node* BST::insert(Node* node, int x) {
    if (!node)
        return new Node(x);

    if (x < node->data)
        node->left = insert(node->left, x);
    else if (x > node->data)
        node->right = insert(node->right, x);

    return node;
}

Node* BST::deleteNode(Node* node, int x) {
    if (!node)
        return nullptr;

    if (x < node->data)
        node->left = deleteNode(node->left, x);

    else if (x > node->data)
        node->right = deleteNode(node->right, x);

    else {
        if (!node->left && !node->right) {
            delete node;
            return nullptr;
        }

        else if (!node->left) {
            Node* temp = node->right;
            delete node;
            return temp;
        }

        else if (!node->right) {
            Node* temp = node->left;
            delete node;
            return temp;
        }

        Node* temp = findMin(node->right);
        node->data = temp->data;
        node->right = deleteNode(node->right, temp->data);
    }

    return node;
}

bool BST::searchNode(Node* node, int x) {
    if (!node)
        return false;

    if (node->data == x)
        return true;

    if (x < node->data)
        return searchNode(node->left, x);

    return searchNode(node->right, x);
}

void BST::preorder(Node* node) {
    if (!node)
        return;

    cout << node->data << " ";
    preorder(node->left);
    preorder(node->right);
}

void BST::inorder(Node* node) {
    if (!node)
        return;

    inorder(node->left);
    cout << node->data << " ";
    inorder(node->right);
}

void BST::postorder(Node* node) {
    if (!node)
        return;

    postorder(node->left);
    postorder(node->right);
    cout << node->data << " ";
}

void BST::search(int x) {
    if (searchNode(root, x))
        cout << x << " found in BST.\n";
    else
        cout << x << " not found in BST.\n";
}

void BST::display() {
    cout << "Preorder: ";
    preorder(root);

    cout << "\nInorder: ";
    inorder(root);

    cout << "\nPostorder: ";
    postorder(root);

    cout << endl;
}

void BST::destroy(Node* node) {
    if (!node)
        return;

    destroy(node->left);
    destroy(node->right);

    delete node;
}

BST::~BST() { destroy(root); }

int main() {
    BST tree;
    tree.insert(0);
    tree.insert(1);
    tree.insert(3);
    tree.insert(2);
    tree.insert(4);
    tree.insert(5);
    tree.display();
    cout << endl;
    tree.deleteElement(5);
    tree.display();
    cout << endl;
    tree.insert(6);
    tree.insert(3);
    tree.insert(7);
    tree.insert(8);
    tree.insert(24);
    tree.display();
    cout << endl;
    tree.search(3);

    return 0;
}
