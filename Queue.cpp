#include <iostream>
#include "FileInfo.h"
#include "Queue.h"
#include <stdexcept>
using namespace std;
template <typename T>
Queue<T>::Queue(){
	front=nullptr;
	rear=nullptr;
	count=0;
}
template <typename T>
Queue<T>::~Queue(){
clear();
}
template <typename T>
Queue<T>::Queue(const Queue<T>& other) {
    front = nullptr;
    rear = nullptr;
    count = 0;
    Node* current = other.front;
    while (current != nullptr) {
        InsertInQueue(current->data);
        current = current->next;
    }
}
template <typename T>
Queue<T>& Queue<T>::operator=(const Queue<T>& other) {
    if (this == &other) {
        return *this;
    }
    clear();
    Node* current = other.front;

    while (current != nullptr) {
        InsertInQueue(current->data);
        current = current->next;
    }
    return *this;
}
template <typename T>
void Queue<T>::InsertInQueue(const T& value){
	
	Node* newNode= new Node(value);
if (isEmpty()) {
        front = rear = newNode;
    }
    else {
        rear->next = newNode;
        rear = newNode;
    }

	count++;
	
}
template <typename T>
T Queue<T>::RemoveFromQueue(){
	if(isEmpty()){
		throw runtime_error("Queue is empty!");
	}
	Node* temp=front;
	T value=temp->data;
	front=front->next;
	delete temp;
	count --;
	if(front==nullptr)	rear=nullptr;
	return value;
}
template <typename T>
T& Queue<T>::getFront(){
	if(isEmpty()){
	throw runtime_error("Queue is empty!");
	}
	 return front->data;
}
template <typename T>
bool Queue<T>::isEmpty()const{
	if(front!=nullptr) return false;
	else return true;
}
template <typename T>
int Queue<T>::getSize()const{
	return count;
}
template <typename T>
void Queue<T>::clear(){
Node* temp;
while(front!=nullptr){
	temp=front;
	front=temp->next;
	delete temp;
}
rear=nullptr;
count=0;
}
template class Queue<FileInfo>;

