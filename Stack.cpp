#ifndef STACK_CPP
#define STACK_CPP

#include "Stack.h"

template<typename T>
Stack<T>::Stack() : top(nullptr), count(0) {}

template<typename T>
Stack<T>::~Stack() {
    clear();
}

template<typename T>
Stack<T>::Stack(const Stack& other) : top(nullptr), count(0) {
    if (other.isEmpty()) return;
    
    Stack<T> temp;
    Node<T>* current = other.top;
    
    while (current) {
        temp.push(current->getData());
        current = current->getNext();
    }
    
    while (!temp.isEmpty()) {
        push(temp.pop());
    }
}

template<typename T>
Stack<T>& Stack<T>::operator=(const Stack& other) {
    if (this != &other) {
        clear();
        if (!other.isEmpty()) {
            Stack<T> temp;
            Node<T>* current = other.top;
            while (current) {
                temp.push(current->getData());
                current = current->getNext();
            }
            while (!temp.isEmpty()) {
                push(temp.pop());
            }
        }
    }
    return *this;
}

template<typename T>
void Stack<T>::push(const T& value) {
    Node<T>* newNode = new Node<T>(value);
    newNode->setNext(top);
    top = newNode;
    count++;
}

template<typename T>
T Stack<T>::pop() {
    if (isEmpty()) {
        throw StackException::emptyStack();
    }
    Node<T>* temp = top;
    T value = top->getData();
    top = top->getNext();
    delete temp;
    count--;
    return value;
}

template<typename T>
T Stack<T>::peek() const {
    if (isEmpty()) {
        throw StackException::emptyStack();
    }
    return top->getData();
}

template<typename T>
bool Stack<T>::isEmpty() const {
    return top == nullptr;
}

template<typename T>
size_t Stack<T>::size() const {
    return count;
}

template<typename T>
void Stack<T>::clear() {
    while (!isEmpty()) {
        pop();
    }
}

#endif