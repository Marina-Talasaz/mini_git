#include <iostream>
#include "ConstQueueIterator.h"
#include <stdexcept>
#include "FileInfo.h"
template <typename T>
ConstQueueIterator<T>::ConstQueueIterator( const Queue<T>& q){
    queue = &q;
    current = q.front;
}

template <typename T>
bool ConstQueueIterator<T>::hasNext() const{
    if(current==nullptr) return false;
    else return true;
}
template <typename T>
 const T& ConstQueueIterator<T>::next(){
    if (!hasNext()){
    throw std::out_of_range("No next element");
  }
    const T& value = current->data;
    current = current->next;

    return value;
}
template <typename T>
void ConstQueueIterator<T>::reset(){
    current = queue->front;
}
template class ConstQueueIterator<FileInfo>;