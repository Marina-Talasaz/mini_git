#ifndef COMMIT_H
#define COMMIT_H

#include <string>
#include "FileInfo.h"

using std::string;

class Commit{
	
	private:
		int id;
		string message;
		string commitTime;
		FileInfo* files;
		int fileCnt;
		Commit* parent;
		Commit* parent2;
		
	public:
		Commit(int id, string message, string commitTime, FileInfo* files, int fileCnt, Commit* parent = nullptr, Commit* parent2 = nullptr);
		~Commit();
		Commit(const Commit&)=delete;
		Commit& operator=(const Commit&)=delete;
		int getId() const;
		string getMessage() const;
		string getCommitTime() const;
		FileInfo* getFiles() const;
		int getFileCnt() const;
		Commit* getParent() const;
		Commit* getParent2() const;
		
		void setParent(Commit* p);
		void setParent2(Commit* p);
};


#endif

