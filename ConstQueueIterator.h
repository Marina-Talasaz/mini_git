#include <iostream>
#ifndef CONSTQUEUEITERATOR_H
#define CONSTQUEUEITERATOR_H
#include "Queue.h"
template <typename T>
class ConstQueueIterator{
	public:
		ConstQueueIterator( const Queue<T>& q);
		bool hasNext()const;
		 const T& next();
		void reset();
	private:
	 const Queue<T>* queue;
	 const typename Queue<T>::Node* current;
};
#endif