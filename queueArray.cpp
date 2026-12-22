#include <iostream>
using namespace std;

template <typename dataType> class Queue {
    enum { def_cap = 100 };
    dataType* Q;
    int capacity, f, n, r;

  public:
    Queue(int cap = def_cap);
    void enqueue(const dataType& elem);
    void dequeue();
    bool empty() const;
    int size() const;
    const dataType* front() const;
    void print() const;
    ~Queue();
};
template <typename dataType>
Queue<dataType>::Queue(int cap)
    : Q(new dataType[cap]), capacity(cap), f(0), n(0), r(0) {};

template <typename dataType>
void Queue<dataType>::enqueue(const dataType& elem){
    if(n == capacity){
        cout << "Queue is full" << endl;
        return;
    }
    Q[r] = elem;
    r = (r + 1) % capacity;
    ++n;
}

template <typename dataType>
void Queue<dataType>::dequeue(){
    if (empty()){
        cout << "Queue is empty" << endl;
        return;
    }
    f = (f + 1) % capacity;
    n--;
}

template <typename dataType> bool Queue<dataType>::empty() const { return n == 0; }

template <typename dataType> int Queue<dataType>::size() const {
    return n;
}

template <typename dataType> const dataType* Queue<dataType>::front() const{
    if (empty()){
        cout << "Empty Queue\n";
        return nullptr;
    }
    return &Q[f];
}

template<typename dataType>
void Queue<dataType>::print() const{
    for (int i = 0; i < n; i++){
        cout << Q[(f + i) % capacity] << " ";
    }
    cout << endl;
}
template <typename dataType> Queue<dataType>::~Queue() { delete[] Q; }

int main() {
    Queue<int> queue;
    queue.enqueue(1);
    queue.enqueue(2);
    cout << queue.front() << endl;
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
    return 0; }