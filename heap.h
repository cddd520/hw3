#ifndef HEAP_H
#define HEAP_H
#include <functional>
#include <stdexcept>
#include <vector>
#include <algorithm>

template <typename T, typename PComparator = std::less<T> >
class Heap
{
public:
  /**
   * @brief Construct a new Heap object
   * 
   * @param m ary-ness of heap tree (default to 2)
   * @param c binary predicate function/functor that takes two items
   *          as an argument and returns a bool if the first argument has
   *          priority over the second.
   */
  Heap(int m=2, PComparator c = PComparator());

  /**
  * @brief Destroy the Heap object
  * 
  */
  ~Heap(){}

  /**
   * @brief Push an item to the heap
   * 
   * @param item item to heap
   */
  void push(const T& item);

  /**
   * @brief Returns the top (priority) item
   * 
   * @return T const& top priority item
   * @throw std::underflow_error if the heap is empty
   */
  T const & top() const;

  /**
   * @brief Remove the top priority item
   * 
   * @throw std::underflow_error if the heap is empty
   */
  void pop();

  /// returns true if the heap is empty

  /**
   * @brief Returns true if the heap is empty
   * 
   */
  bool empty() const;

    /**
   * @brief Returns size of the heap
   * 
   */
  size_t size() const;

private:
  /// Add whatever helper functions and data members you need below
  void trickleUp(int loc);
  void heapify(int loc);

  std::vector<T> data_; // main container of the heap
  int m_; // m-nary
  PComparator comp_; // functor for comparison

};

// Add implementation of member functions here
// constructor
template <typename T, typename PComparator>
Heap<T, PComparator>::Heap(int m, PComparator c): m_(m), comp_(c) {}

// when pushing element into the heap, we use trickleUp to move bottom element up
template <typename T, typename PComparator>
void Heap<T, PComparator>::trickleUp(int loc)
{
  int parent = (loc - 1) / m_;
  // check whether the parent index is smaller than 0 first.
  if (parent >= 0 && comp_(data_[loc], data_[parent]))
  {
    // swap and recursive
    std:: swap(data_[loc], data_[parent]);
    loc = parent;
    trickleUp(loc);
  }

}
// return whether the heap is empty
template <typename T, typename PComparator>
bool Heap<T, PComparator>::empty() const
{
  return data_.empty();
}
// return the size of the heap
template <typename T, typename PComparator>
size_t Heap<T, PComparator>::size() const
{
  return data_.size();
}

// when pop an element, we use heapify to move top element down
template <typename T, typename PComparator>
void Heap<T, PComparator>::heapify(int loc)
{
  // find the smallest/largest child first
  int bestLoc = m_ * loc + 1;
  if (bestLoc >= this->size())
  {
    return;
  }

  for (int i = 2; i <= m_; i++)
  {
    // check whether the child is out of bounds
    if ((m_ * loc + i) >= this->size())
    {
      break;
    }
    if (comp_(data_[m_ * loc + i], data_[bestLoc]))
    {
      bestLoc = m_ * loc + i;
    }
  }
  // compare and swich
  if (comp_(data_[bestLoc], data_[loc]))
  {
    std::swap(data_[bestLoc], data_[loc]);
    loc = bestLoc;
    // do the recursive step
    heapify(loc);
  }

}
// push the element using trickleup
template <typename T, typename PComparator>
void Heap<T, PComparator>::push(const T& item)
{
  data_.push_back(item);
  trickleUp(this->size() - 1);
}

// We will start top() for you to handle the case of 
// calling top on an empty heap
template <typename T, typename PComparator>
T const & Heap<T,PComparator>::top() const
{
  // Here we use exceptions to handle the case of trying
  // to access the top element of an empty heap
  if(empty()){
    // ================================
    // throw the appropriate exception
    // ================================
    throw std::out_of_range("error");


  }
  // If we get here we know the heap has at least 1 item
  // Add code to return the top element
  return data_[0];



}


// We will start pop() for you to handle the case of 
// calling top on an empty heap
template <typename T, typename PComparator>
void Heap<T,PComparator>::pop()
{
  if(empty()){
    // ================================
    // throw the appropriate exception
    // ================================
    throw std::out_of_range("error");


  }
  // swich the first and last element first
  std::swap(data_[0], data_[this->size()-1]);
  // delete last element
  data_.pop_back();
  // use heapify
  heapify(0);

}



#endif

