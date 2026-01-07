#pragma once

#include <array>
#include <cstddef>
#include <stdexcept>

template <typename T, unsigned int MaxDepth>
class Stack {
private:
    std::array<T, MaxDepth> data;
    unsigned int top_idx = 0;

public:
    void push(
        const T& val
    ) {
        if(top_idx >= MaxDepth) 
            throw std::overflow_error("stack overflow");

        data[top_idx++] = val;
    }

    T pop() {
        if(top_idx == 0)
            throw std::underflow_error("stack underflow");

        return data[--top_idx];
    }

    size_t size() const { 
        return top_idx; 
    }
};
