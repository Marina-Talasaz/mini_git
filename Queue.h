#include <iostream>
#ifndef QUEUE_H
#define QUEUE_H

template <typename T>
class QueueIterator;
template <typename T>
class Queue{
	public:
		friend class QueueIterator<T>;
		Queue();
		~Queue();
		Queue(const Queue<T>& other);
        Queue<T>& operator=(const Queue<T>& other);
		void InsertInQueue(const T& value);
		T RemoveFromQueue();
		T& getFront();
		bool isEmpty()const;
		int getSize()const;
		void clear();
	private:
		struct Node{
			T data;
			Node* next;
			Node(const T &value): data(value), next(nullptr) {
			}
		};
		Node* front;
		Node* rear;
		int count;
};
#endif
