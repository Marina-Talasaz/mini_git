#include <string>
#include "Commit.h"
using std::string;

Commit::Commit(int id, string message, string commitTime, FileInfo* files, int fileCnt, Commit* parent, Commit* parent2)
:id(id), message(message), commitTime(commitTime), files(nullptr), fileCnt(fileCnt),parent(parent), parent2(parent2){
	
	if(fileCnt>0 && files!=nullptr){
		this->files = new FileInfo[fileCnt];
		for(int i=0; i<fileCnt ; i++){
			this->files[i] = files[i];
		}
	}
}

Commit::~Commit(){
	delete[] files;
}

int Commit::getId() const {return id;}

string Commit::getMessage() const {return message;}

string Commit::getCommitTime() const {return commitTime;}

FileInfo* Commit::getFiles() const {return files;}

int Commit::getFileCnt() const {return fileCnt;}

Commit* Commit::getParent() const {return parent;}

Commit* Commit::getParent2() const {return parent2;}

void Commit::setParent(Commit* p) {
	parent = p;
}

void Commit::setParent2(Commit* p) {
    parent2 = p;
}
