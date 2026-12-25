#include <iostream>
#ifndef QUEUEITERATOR_H
#define QUEUEITERATOR_H
#include "Queue.h"
template <typename T>
class QueueIterator{
	public:
		QueueIterator(const Queue<T>& q);
		bool hasNext()const;
		const T& next();
		void reset();
	private:
	const Queue<T>* queue;
	const typename Queue<T>::Node* current;
};
#endif