#ifndef STACK_H
#define STACK_H

#include "Node.h"
#include "StackException.h"

// Основной стек для вычисления постфиксных выражений

template<typename T>
class Stack {
private:
    Node<T>* top;
    size_t count;
    
public:
    Stack();
    ~Stack();
    Stack(const Stack& other);
    Stack& operator=(const Stack& other);
    
    void push(const T& value);
    T pop();
    T peek() const;
    bool isEmpty() const;
    size_t size() const;
    void clear();
};

#include "Stack.cpp"
#endif