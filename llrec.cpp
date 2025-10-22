#include "llrec.h"

//*********************************************
// Provide your implementation of llpivot below
//*********************************************

void llpivot (Node*& head, Node*& smaller, Node*& larger, int pivot)
{
  // base case
  if (head == nullptr)
  {
    smaller = nullptr;
    larger = nullptr;
    return;
  }
  // record a temp node (next) to pass to inference
  Node* tempNext = head -> next;
  Node* temp = head;
  // recursive step (head recursion)
  llpivot(tempNext, smaller, larger, pivot);
  // see what should we put for current node
  if (temp -> val <= pivot)
  {
    temp -> next = smaller;
    smaller = temp;
  }

  else
  {
    temp -> next = larger;
    larger = temp;
  }
  // point head to hullptr
  head = nullptr;
}

