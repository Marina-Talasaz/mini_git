#include <iostream>
#include "QueueIterator.h"
#include <stdexcept>
#include "FileInfo.h"
template <typename T>
QueueIterator<T>::QueueIterator(const Queue<T>& q){
    queue = &q;
    current = q.front;
}
template <typename T>
bool QueueIterator<T>::hasNext() const{
    if(current==nullptr) return false;
    else return true;
}
template <typename T>
const T& QueueIterator<T>::next(){
    if (!hasNext()){
    throw std::out_of_range("No next element");
  }
    const T& value = current->data;
    current = current->next;

    return value;
}
template <typename T>
void QueueIterator<T>::reset(){
    current = queue->front;
}
template class QueueIterator<FileInfo>;