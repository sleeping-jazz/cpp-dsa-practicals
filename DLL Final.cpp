#include <iostream>
using namespace std;

typedef string dataType;
struct Node {
  private:
    dataType data;
    Node* prev;
    Node* next;
    friend class DLL;
};

class DLL {
    Node* header;
    Node* trailer;

  public:
    DLL();
    bool empty() const;
    void insertFront(const dataType& x);
    void insertBack(const dataType& x);
    void removeFront();
    void removeBack();
    void print() const;
    ~DLL();
};

DLL::DLL() {
    header = new Node;
    trailer = new Node;
    header->next = trailer;
    header->prev = nullptr;
    trailer->next = nullptr;
    trailer->prev = header;
}

bool DLL::empty() const { return header->next == trailer; }

void DLL::insertFront(const dataType& x) {
    Node* newNode = new Node;
    newNode->data = x;
    newNode->next = header->next;
    newNode->prev = header;
    newNode->next->prev = newNode;
    header->next = newNode;
}

void DLL::insertBack(const dataType& x) {
    Node* newNode = new Node;
    newNode->data = x;
    newNode->next = trailer;
    newNode->prev = trailer->prev;
    newNode->prev->next = newNode;
    trailer->prev = newNode;
}

void DLL::removeFront() {
    if (empty()) {
        cout << "DLL is already empty" << endl;
        return;
    }
    Node* deleteNode = header->next;
    header->next = deleteNode->next;
    deleteNode->next->prev = header;
    delete deleteNode;
}

void DLL::removeBack() {
    if (empty()) {
        cout << "DLL is already empty" << endl;
        return;
    }
    Node* deleteNode = trailer->prev;
    trailer->prev = deleteNode->prev;
    deleteNode->prev->next = trailer;
    delete deleteNode;
}

void DLL::print() const {
    if (empty()) {
        cout << "Empty" << endl;
        return;
    }
    Node* temp = header->next;
    while (temp != trailer) {
        cout << temp->data;
        if (temp->next != trailer)
            cout << " -> ";
        else
            cout << endl;
        temp = temp->next;
    }
}

DLL::~DLL() {
    while (!empty())
        removeFront();
    delete header;
    delete trailer;
}
int main() {
    DLL list;
    list.print();
    list.removeFront();
    list.removeBack();
    cout << list.empty() << endl;
    list.insertFront("A");
    cout << list.empty() << endl;
    list.removeFront();
    cout << list.empty() << endl;
    list.insertFront("A");
    list.insertBack("B");
    list.print();
    list.insertBack("C");
    list.insertBack("D");
    list.print();
    list.removeBack();
    list.print();
    list.removeFront();
    list.print();
    return 0;
}