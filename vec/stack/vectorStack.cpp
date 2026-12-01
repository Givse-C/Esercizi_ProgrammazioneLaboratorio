#include <iostream>
#include <vector>

class stack{
    public:
        stack();
        stack(const stack& s);
        void push(int n);
        void pop();
        int top() const;
        bool isempty() const;
    private:
        std::vector<int> v;
};

stack::stack(){}

stack::stack(const stack& s){
    v = s.v;
}

void stack::push(int n){
    v.push_back(n);
}

void stack::pop(){
    if(!v.empty())
        v.pop_back();
}

int stack::top() const{
    return v.at(v.size() - 1);
}

bool stack::isempty() const{
    return v.empty();
}