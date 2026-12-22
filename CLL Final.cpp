#include <iostream>
using namespace std;

typedef string dataType;
struct Node {
  private:
    dataType data;
    Node* next;
    friend class CLL;
};

class CLL {
    Node* cursor = nullptr;

  public:
    bool empty() const;
    void insert(const dataType& x);
    void remove(const dataType& x);
    const Node* search(const dataType& x) const;
    void print() const;
    ~CLL();
};

bool CLL::empty() const { return !cursor; }

void CLL::insert(const dataType& x) {
    Node* newNode = new Node;
    newNode->data = x;
    if (!cursor) {
        cursor = newNode;
        newNode->next = cursor;
    } else {
        newNode->next = cursor->next;
        cursor->next = newNode;
    }
}

void CLL::remove(const dataType& x) {
    if (empty()) {
        cout << "List is empty" << endl;
        return;
    }
    Node* temp = cursor;
    if (temp->data == x && temp->next == temp){
        delete temp;
        cursor = nullptr;
        return;
    }
    while (temp->next->data != x) {
        temp = temp->next;
        if (temp == cursor) {
            cout << "Node not found." << endl;
            return;
        }
    }
    Node* deleteNode = temp->next;
    temp->next = deleteNode->next;
    if (deleteNode == cursor)
        cursor = temp;
    delete deleteNode;
}

const Node* CLL::search(const dataType& x) const {
    if (empty()) {
        cout << "List is empty";
        return nullptr;
    }
    if (cursor->data == x)
        return cursor;
    Node* temp = cursor;
    while (temp->data != x) {
        temp = temp->next;
        if (temp == cursor) {
            cout << "Not found." << endl;
            return nullptr;
        }
    }
    return temp;
}

void CLL::print() const {
    if (empty()) {
        cout << "Empty" << endl;
        return;
    }
    Node* temp = cursor;
    do {
        cout << temp->data << " -> ";
        temp = temp->next;
    } while (temp != cursor);
    cout << temp->data << endl;
}

CLL::~CLL() {
    while (!empty())
        remove(cursor->data);
}

int main() {
    CLL list;
    cout << list.empty() << endl;
    list.insert("A");
    cout << list.empty() << endl;
    list.remove("A");
    cout << list.empty() << endl;
    list.insert("A");
    list.insert("B");
    if (list.search("A"))
        cout << "Found";
    else
        cout << "Not Found";
    return 0;
}