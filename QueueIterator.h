#ifndef QUEUEITERATOR_H
#define QUEUEITERATOR_H
#include "Queue.h"
template <typename T>
class QueueIterator {
public:
    QueueIterator(Queue<T>& q);
    bool hasNext() const;
    T& next();
    void reset();
private:
    Queue<T>* queue;
    typename Queue<T>::Node* current;
};

#endif