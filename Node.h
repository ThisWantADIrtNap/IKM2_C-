#ifndef NODE_H
#define NODE_H

// Стековый узел для хранения операций любых размеров

template<typename T>
class Node { 
private:
    T data;
    Node* next;
    
public:
    Node(const T& value);
    
    T getData() const;
    Node* getNext() const;
    void setNext(Node* newNext);
};

#include "Node.cpp"
#endif