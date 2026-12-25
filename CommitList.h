#ifndef COMMITLIST_H
#define COMMITLIST_H

#include "LinkedList.h"

class CommitList {

	private:
		LinkedList commits;

	public:
    	CommitList();
	
    	void addCommit(Commit* commit);
		
	    Commit* findCommit(int id) const;

	    bool removeCommit(int id);

    	LinkedList::Node* getHead() const;

		void setHead(LinkedList::Node* newHead);
		
    	int getSize() const;

    	bool isEmpty() const;

    	void clear();
};

#endif
