#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "Commit.h"

class LinkedList {
	public:
    	struct Node {
    	    Commit* data;
    	    Node* next;
	
	        Node(Commit* value) : data(value), next(nullptr) {}
	    };

	private:
	    Node* head;
	    Node* tail;
	    int count;

	public:
	    LinkedList();
	    ~LinkedList();
	    LinkedList(const LinkedList&) = delete;
	    LinkedList& operator=(const LinkedList&) = delete;
	
	    void setHead(Node* newHead);
	    void append(Commit* value);
	    Node* getHead() const;
	    int size() const;
	    bool isEmpty() const;
	    bool remove(int commitId);
	    Commit* find(int commitId) const ;
	
	    void clear();
};

#endif
