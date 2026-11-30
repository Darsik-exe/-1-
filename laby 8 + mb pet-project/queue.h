#pragma once 

#include <iostream>

template <typename T>
class queue {
   public:
    queue() {}
    
    ~queue() {
        while (!empty()) 
            pop();
    }

    bool empty() const {
        return (m_sz == 0);
    }

    const int& size() const {
        return m_sz;
    }

    const T& front() const {
        if (empty()) {
            std::cerr << "Error: Queue is empty.";

            exit(0);
        }

        return (begin -> m_value);
    }

    void push(const T& value) {
        node* nw = new node(value);
        
        nw -> left = end;

        if (!m_sz)
            begin = nw;
        else 
            end -> right = nw;

        end = nw;

        ++m_sz;

        return;
    }

    void pop() {
        if (empty()) {
            std::cerr << "Error: Queue is empty.";

            exit(0);
        }

        node* nw = begin -> right;
        delete begin;
        begin = nw;

        --m_sz;

        return;
    }

   private:
    struct node {
        T m_value;

        node* left = nullptr;
        node* right = nullptr;

        node (const T& value) {
            m_value = value;
        }
    };

    node* begin = nullptr;
    node* end = nullptr;
    
    int m_sz = 0;
};