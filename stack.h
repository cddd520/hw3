#ifndef STACK_H
#define STACK_H

#include <vector>
#include <stdexcept>

// Use inheritance from std::vector (choose public/private) as appropriate
template <typename T>
class Stack: private std::vector<T> // private inheritance because don't want users to access to vector methods using stack
{
public:
    Stack(){}
    ~Stack(){}
    
    // return whether it is empty
    bool empty() const
    {
        return this->std::vector<T>::empty();
    }
    // retrun the size of the stack
    size_t size() const
    {
        return this->std::vector<T>::size();
    }
    // push the item into the stack
    void push(const T& item)
    {
        this -> push_back(item);
    }
    // pop the item
    void pop()
    {
        if (this -> empty())
        {
            throw std::underflow_error("error");
        }
        else
        {
            this -> pop_back();
        }
    }  // throws std::underflow_error if empty
    // return top of the item of the stack
    const T& top() const
    {
        if (this -> empty())
        {
            throw std::underflow_error("error");
        }
        else
        {
            return this -> back();
        }
    }
    // throws std::underflow_error if empty
    // Add other members only if necessary

};


#endif