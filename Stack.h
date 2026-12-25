#include <iostream>
#ifndef STACK_H
#define STACK_H
template <typename T>
class Stack{
	public:
		Stack();
		~Stack();
		void push(const T &value);
		T pop();
		T& peek();
		bool isEmpty()const;
		int getSize()const;
		void clear();
	private:
		struct Node{
			T data;
			Node* next;
			Node(const T &value):data(value),next(nullptr){
			}
		};
		Node* top;
		int count;
};
#endif