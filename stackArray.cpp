#include <iostream>
using namespace std;

template <typename dataType> class Stack {
    enum { def_cap = 100 };
    int capacity;
    dataType* S;
    int t_index;

  public:
    Stack(int cap = def_cap);
    void push(const dataType& elem);
    void pop();
    const dataType* top() const;
    bool empty() const;
    int size() const;
    void print() const;
    ~Stack();
};

template <typename dataType>
Stack<dataType>::Stack(int cap)
    : S(new dataType[cap]), capacity(cap), t_index(-1) {}

template <typename dataType> void Stack<dataType>::push(const dataType& elem) {
    if (t_index == capacity - 1) {
        cout << "Stack is full\n";
        return;
    }
    S[++t_index] = elem;
}

template <typename dataType> void Stack<dataType>::pop() {
    if (empty()) {
        cout << "Empty Stack" << endl;
        return;
    }
    t_index--;
}

template <typename dataType> const dataType* Stack<dataType>::top() const {
    if (empty()) {
        cout << "Empty Stack" << endl;
        return nullptr;
    }
    return &S[t_index];
}

template <typename dataType> bool Stack<dataType>::empty() const {
    return t_index < 0;
}

template <typename dataType> int Stack<dataType>::size() const {
    return t_index + 1;
}

template <typename dataType> void Stack<dataType>::print() const {
    if (empty()) {
        cout << "Empty Stack" << endl;
        return;
    }
    for (int i = 0; i < size(); i++) {
        cout << S[i] << " ";
    }
    cout << endl;
}

template <typename dataType> Stack<dataType>::~Stack() { delete[] S; }

int main() {
    Stack<float> calculator;
    string exp = "*+/3453";
    int size = exp.length();

    for (int i = size - 1; i >= 0; i--) {
        if (isdigit(exp[i]))
            calculator.push(exp[i] - '0');
        else {
            if (!calculator.top()) {
                cout << "Expression needs to have sufficient operands\n";
                return 1;
            }
            float a = *calculator.top();
            calculator.pop();
            if (!calculator.top()) {
                cout << "Expression needs to have sufficient operands\n";
                return 1;
            }
            float b = *calculator.top();
            calculator.pop();

            switch (exp[i]) {
            case '+':
                calculator.push(a + b);
                break;
            case '-':
                calculator.push(a - b);
                break;
            case '*':
                calculator.push(a * b);
                break;
            case '/':
                if (b == 0) {
                    cout << "Division by 0\n";
                    return 1;
                }
                calculator.push(a / b);
                break;
            default:
                cout << "Unidentified operator\n";
                return 1;
            }
        }
    }
    if (calculator.size() != 1) {
        cout << "Invalid expression\n";
        return 1;
    }
    cout << *calculator.top();
    return 0;
}
