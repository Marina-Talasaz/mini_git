#ifndef FILEINFO_H
#define FILEINFO_H
#include <string>
using std::string;
struct FileInfo{
	string fileName;
	string filePath;
	long long size;
	string content;
};
#endif