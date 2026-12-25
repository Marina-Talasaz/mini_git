#include <iostream>
#include "Stack.h"
#include "FileInfo.h"
#include <stdexcept>
#include "Queue.h"
template <typename T>
Stack<T>::Stack(){
	top=nullptr;
	count=0;
}
template <typename T>
Stack<T>::~Stack(){
	clear();
}
template <typename T>
void Stack<T>::push(const T &value){
	Node* newNode=new Node(value);
	newNode->next=top;
	top=newNode;
	count++;
}
template <typename T>
T Stack<T>::pop(){
	if(isEmpty()){
		throw std::runtime_error("Stack is empty!");
	}
	Node* temp=top;
	T value= temp->data;
	top=temp->next;
	delete temp;
	count--;
	return value;
}
template <typename T>
T& Stack<T>::peek(){
	if(isEmpty()){
		throw std::runtime_error("Stack is empty!");
	}
   return top->data;
}
template <typename T>
bool Stack<T>::isEmpty()const{
	if(top!=nullptr) return false;
	else return true;
}
template <typename T>
int Stack<T>::getSize()const{
	return count;
}
template <typename T>
void Stack<T>::clear(){
	Node* temp;
	while(top!=nullptr){
		temp=top;
		top=temp->next;
		delete temp;
	}
	count=0;
}
template class Stack<Queue<FileInfo>>;