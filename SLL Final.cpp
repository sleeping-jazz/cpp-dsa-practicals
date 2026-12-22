#include <iostream>
using namespace std;

typedef string dataType;
struct Node {
  private:
    dataType data;
    Node* next = nullptr;
    friend class SLL;
};

class SLL {
    Node* head = nullptr;
    int size = 0;
    Node* traverse(int i) const;
  public:
    void insertFront(const dataType& x);
    void insert(const dataType& x, int i);
    void removeFront();
    void remove(int i);
    const Node* search(const dataType& x) const;
    void print() const;
    ~SLL();
};

void SLL::insertFront(const dataType& x) {
    Node* newNode = new Node;
    newNode->data = x;
    newNode->next = head;
    head = newNode;
    size++;
}

Node* SLL::traverse(int i) const {
    Node* temp = head;
    for (int h = 2; h <= i; h++) {
        temp = temp->next;
    }
    return temp;
}
void SLL::insert(const dataType& x, int i) {
    if (i < 1 || i > size + 1) {
        cout << "1 <= i <= " << size + 1 << endl;
    } else if (i == 1) {
        insertFront(x);
    } else {
        Node* prevNode = traverse(i - 1);
        Node* newNode = new Node;
        newNode->data = x;
        newNode->next = prevNode->next;
        prevNode->next = newNode;
        size++;
    }
}

void SLL::removeFront() {
    if (!head) {
        cout << "List is empty" << endl;
        return;
    }
    Node* deleteNode = head;
    head = head->next;
    delete deleteNode;
    size--;
}

void SLL::remove(int i) {
    if (i < 1 || i > size) {
        cout << "1 <= i <= " << size << endl;
    } else if (i == 1) {
        removeFront();
    } else {
        Node* prevNode = traverse(i - 1);
        Node* deleteNode = prevNode->next;
        prevNode->next = deleteNode->next;
        delete deleteNode;
        size--;
    }
}

const Node* SLL::search(const dataType& x) const {
    Node* temp = head;
    while (temp && temp->data != x) {
        temp = temp->next;
    }
    return temp;
}

void SLL::print() const {
    Node* temp = head;
    if (!temp) {
        cout << "Empty list" << endl;
        return;
    }
    while (temp) {
        cout << temp->data;
        if (temp->next)
            cout << " -> ";
        else
            cout << endl;

        temp = temp->next;
    }
}

SLL::~SLL() {
    while (head) {
        removeFront();
    }
}

int main() {
    SLL list;
    list.insertFront("A");
    list.insert("B", 2);
    list.print();
    list.removeFront();
    list.print();
    list.insert("A", 1);
    list.print();
    list.insert("C", 3);
    list.insert("D", 4);
    list.insert("E", 5);
    list.print();
    list.remove(4);
    list.print();
    if (list.search("D"))
        cout << "Element found" << endl;
    else
        cout << "Element not found" << endl;

    return 0;
}