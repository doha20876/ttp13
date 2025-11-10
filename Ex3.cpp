#include <iostream>
#include <memory>
#include <stdexcept>
using namespace std;

template<typename T>
class StackOverflow : public runtime_error { public: StackOverflow() : runtime_error("Stack overflow"){} };
template<typename T>
class StackUnderflow : public runtime_error { public: StackUnderflow() : runtime_error("Stack underflow"){} };

template<typename T>
class Stack {
    unique_ptr<T[]> data;
    size_t capacity;
    size_t top;
public:
    Stack(size_t cap=10) : data(make_unique<T[]>(cap)), capacity(cap), top(0) {}
    template<typename Iter>
    Stack(Iter begin, Iter end){
        capacity = distance(begin,end);
        data = make_unique<T[]>(capacity);
        top=0;
        for(auto it=begin; it!=end; ++it) data[top++]=*it;
    }
    void push(const T& val){
        if(top>=capacity) throw StackOverflow<T>();
        data[top++]=val;
    }
    void pop(){
        if(top==0) throw StackUnderflow<T>();
        top--;
    }
    T peek() const{
        if(top==0) throw StackUnderflow<T>();
        return data[top-1];
    }
    bool empty() const { return top==0; }
    size_t size() const { return top; }
};

int main(){
    Stack<int> s(5);
    s.push(1); s.push(2);
    cout << s.peek() << endl;
    s.pop();
    cout << s.peek() << endl;
}
