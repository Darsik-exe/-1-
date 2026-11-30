#pragma once

#include <iostream>

template <typename T>
class stack {
   public:
    void push(T value) {
        node* nw = new node(value);
        nw -> next = m_last;
        m_last = nw;
        ++m_sz;
        
        return;
    }

    bool empty() const {
        return (m_sz == 0);
    }

    const int& size() const {
        return m_sz;
    }

    const T& top() const {
        if (empty()) {
            std::cerr << "Error: stack is empty.";

            exit(0);
        }

        return (m_last -> value);
    }

    void pop() {  
        if (empty()) {
            std::cerr << "Error: stack is empty.";

            exit(0);
        }
        
        node* next = m_last -> next;
        delete m_last;

        m_last = next;

        --m_sz;

        return;
    }

    ~stack() {
        while (!empty()) 
            pop();
    }

   private:
    struct node {
        T value;
        node* next = nullptr;

        node(T value) {
            this -> value = value;
        }
    };

    node* m_last = nullptr;
    int m_sz = 0;
};