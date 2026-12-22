#include <iostream>
using namespace std;

typedef float dataType;
struct Node {
  private:
    dataType data;
    Node* next;
    friend class SLL;
};

class SLL {
    Node* head = nullptr;
    int n = 0;

  public:
    void insertFront(const dataType& elem);
    void removeFront();
    const dataType* front() const;
    int size() const;
    bool empty() const;
    ~SLL();
};

void SLL::insertFront(const dataType& elem) {
    Node* newNode = new Node;
    newNode->data = elem;
    newNode->next = head;
    head = newNode;
    n++;
}

void SLL::removeFront() {
    if (empty()) {
        cout << "Stack is empty";
        return;
    }
    Node* deleteNode = head;
    head = deleteNode->next;
    delete deleteNode;
    n--;
}

const dataType* SLL::front() const {
    if (empty()) {
        cout << "Stack is empty";
        return nullptr;
    }
    return &head->data;
}

bool SLL::empty() const { return head == nullptr; }

int SLL::size() const { return n; }

SLL::~SLL() {
    while (!empty()) {
        removeFront();
    }
}

int main() {
    SLL calculate;
    string exp = "12457+-/*";
    int length = exp.length();
    for (int i = 0; i < length; i++) {
        if (isdigit(exp[i])) {
            calculate.insertFront(exp[i] - '0');
        } else {
            if (!calculate.front()) {
                cout << "Insufficient operands\n";
                return 1;
            }
            float a = *calculate.front();
            calculate.removeFront();
            if (!calculate.front()) {
                cout << "Insufficient operands\n";
                return 1;
            }
            float b = *calculate.front();
            calculate.removeFront();

            switch (exp[i]) {
            case '+':
                calculate.insertFront(a + b);
                break;
            case '-':
                calculate.insertFront(b - a);
                break;
            case '*':
                calculate.insertFront(a * b);
                break;
            case '/':
                if (a == 0) {
                    cout << "Division by 0\n";
                    return 1;
                }
                calculate.insertFront(b / a);
                break;
            default:
                cout << "Unidentified operator\n";
                return 1;
            }
        }
    }
    if (calculate.size() != 1) {
        cout << "Invalid expression\n";
        return 1;
    }
    cout << *calculate.front();
    return 0;
}
