#ifndef __STACK_H__
#define __STACK_H__

#include <string>

template <typename T>
class Stack {
private:
    int capacity;
    int top_index;
    T* data;

public:
    Stack(int sz) : capacity(sz), top_index(-1) {
        if (sz <= 0) {
            throw std::string("Stack size must be positive");
        }
        data = new T[capacity];
    }

    Stack(const Stack& other) : capacity(other.capacity), top_index(other.top_index) {
        data = new T[capacity];
        for (int i = 0; i <= top_index; ++i) {
            data[i] = other.data[i];
        }
    }

    ~Stack() {
        delete[] data;
    }

    Stack& operator=(const Stack& other) {
        if (this != &other) {
            delete[] data;
            capacity = other.capacity;
            top_index = other.top_index;
            data = new T[capacity];
            for (int i = 0; i <= top_index; ++i) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    bool is_empty() const { return top_index == -1; }
    bool is_full() const { return top_index == capacity - 1; }

    void push(const T& value) {
        if (is_full()) {
            throw std::string("Stack overflow");
        }
        data[++top_index] = value;
    }

    void pop() {
        if (is_empty()) {
            throw std::string("Stack underflow");
        }
        --top_index;
    }

    T top() const {
        if (is_empty()) {
            throw std::string("Stack is empty");
        }
        return data[top_index];
    }

    bool operator==(const Stack& other) const {
        if (capacity != other.capacity || top_index != other.top_index) {
            return false;
        }
        for (int i = 0; i <= top_index; ++i) {
            if (!(data[i] == other.data[i])) {
                return false;
            }
        }
        return true;
    }

    bool operator!=(const Stack& other) const {
        return !(*this == other);
    }
};

#endif