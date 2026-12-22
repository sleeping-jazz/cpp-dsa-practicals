#include <iostream>
using namespace std;

typedef int dataType;

struct Node {
    dataType data;
    Node* next;
    friend class Queue;
};
class Queue {
    Node* cursor = nullptr;
    int n = 0;

  public:
    void enqueue(const dataType& elem);
    void dequeue();
    bool empty() const;
    int size() const;
    const dataType* front() const;
    void print() const;
    ~Queue();
};

void Queue::enqueue(const dataType& elem) {
    Node* newNode = new Node;
    newNode->data = elem;
    if (empty()) {
        cursor = newNode;
        newNode->next = cursor;
    } else {
        newNode->next = cursor->next;
        cursor->next = newNode;
        cursor = cursor->next;
    }
    ++n;
}

void Queue::dequeue() {
    if (empty()) {
        cout << "Empty\n";
        return;
    }
    if(size() == 1){
        delete cursor;
        cursor = nullptr;
        --n;
        return;
    }
    Node* deleteNode = cursor->next;
    cursor->next = deleteNode->next;
    delete deleteNode;
    --n;
}

bool Queue::empty() const { return n == 0; }

int Queue::size() const { return n; }

const dataType* Queue::front() const {
    if (empty()) {
        cout << "Queue is empty";
        return nullptr;
    }
    return &cursor->next->data;
}

void Queue::print() const{
    if (empty()){
        cout << "Empty";
        return;
    }
    Node* temp = cursor->next;

    do{
        cout << temp->data << " ";
        temp = temp->next;
    } while (temp != cursor);
    cout << endl;
}
Queue::~Queue() {
    while (!empty())
        dequeue();
}

int main() {
    Queue queue;
    queue.enqueue(1);
    queue.enqueue(2);
    cout << *queue.front() << endl;
    queue.enqueue(3);
    queue.enqueue(4);
    queue.enqueue(5);
    queue.enqueue(6);
    queue.enqueue(7);
    queue.enqueue(8);
    queue.enqueue(9);
    queue.enqueue(10);
    queue.print();
    queue.dequeue();
    queue.print();
    return 0;
}
