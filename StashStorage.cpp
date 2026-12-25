#include "StashStorage.h"
#include "QueueIterator.h"

#include <cstdint>
#include <limits>

using namespace std;
using std::cout;
using std::endl;
StashStorage::StashStorage(const string& path) {
    filePath = path;
}

bool StashStorage::writeString(ofstream& out,const string& str) {
    uint64_t length = str.size();
    out.write(reinterpret_cast<const char*>(&length),sizeof(length));
    if (length > 0) {
        out.write(str.data(), static_cast<streamsize>(length));
    }
    return static_cast<bool>(out);
}

bool StashStorage::readString(ifstream& in,string& str) {
    uint64_t length = 0;
    in.read(reinterpret_cast<char*>(&length),sizeof(length));
    if (!in || length > 100000000) {
    	cout<<"Failed reading from storage! "<<endl;
        return false;
    }
    str.resize(static_cast<size_t>(length));
    if (length > 0) {
        in.read(&str[0], static_cast<streamsize>(length));
    }
    return static_cast<bool>(in);
}
bool StashStorage::save(Stack<Queue<FileInfo>>& stashStack) {
    ofstream out(filePath.c_str(),ios::binary | ios::trunc);

    if (!out) {
    	cout<<"Failed at opening file!"<<endl;
                    return false;
    }
    uint64_t stashCount = stashStack.getSize();
    out.write(reinterpret_cast<const char*>(&stashCount),sizeof(stashCount));

    if (!out) {
    	cout<<"Failed at saving data!"<<endl;
                    return false;
    }

    Stack<Queue<FileInfo>> tempStack;

    bool success = true;

    while (!stashStack.isEmpty()) {
        Queue<FileInfo> currentStash = stashStack.pop();
        uint64_t fileCount = currentStash.getSize();
        out.write(reinterpret_cast<const char*>(&fileCount),sizeof(fileCount));
        if (!out) {
        	cout<<"Failed at saving data!"<<endl;
            success = false;
            tempStack.push(currentStash);
            break;
        }
        QueueIterator<FileInfo> it(currentStash);
        while (it.hasNext()) {
            const FileInfo& file = it.next();
            if (!writeString(out, file.fileName) ||
                !writeString(out, file.filePath)) {
                success = false;
                cout<<"Failed at saving data!"<<endl;
                break;
            }
            out.write(reinterpret_cast<const char*>(&file.size),sizeof(file.size));
            if (!out || !writeString(out, file.content)) {
                success = false;
                cout<<"Failed at saving data!"<<endl;
                break;
            }
        }
        tempStack.push(currentStash);
        if (!success) {
            break;
        }
    }

    while (!tempStack.isEmpty()) {
        stashStack.push(tempStack.pop());
    }

    return success && static_cast<bool>(out);
}
bool StashStorage::load(Stack<Queue<FileInfo>>& stashStack) {
    ifstream in(filePath.c_str(), ios::binary);
    if (!in) {
      	cout<<"Failed at opening file!"<<endl;
                    return false;  
    }
    uint64_t stashCount = 0;
    in.read(reinterpret_cast<char*>(&stashCount),sizeof(stashCount));
    if (!in || stashCount > 100000) {
    	cout<<"Failed at opening file!"<<endl;
                    return false; 
    }
    Stack<Queue<FileInfo>> tempStack;
    for (uint64_t i = 0; i < stashCount; i++) {
        uint64_t fileCount = 0;
        in.read(reinterpret_cast<char*>(&fileCount),sizeof(fileCount));

        if (!in || fileCount > 100000) {
        cout<<"Failed at loading data!"<<endl;
                    return false; 
        }
        Queue<FileInfo> currentStash;

        for (uint64_t j = 0; j < fileCount; j++) {
            FileInfo file;
            if (!readString(in, file.fileName)){
            	cout<<"Failed at loading data!"<<endl;
                    return false; 
			}
            if (!readString(in, file.filePath)){
            	cout<<"Failed at loading data!"<<endl;
                    return false; 
			}
            in.read(reinterpret_cast<char*>(&file.size),
                    sizeof(file.size));
            if (!in || file.size < 0){
            	cout<<"Failed at loading data!"<<endl;
                    return false; 
			}
            if (!readString(in, file.content)){
            	cout<<"Failed at loading data!"<<endl;
                    return false; 
			}
            currentStash.InsertInQueue(file);
        }
        tempStack.push(currentStash);
    }

    stashStack.clear();

    while (!tempStack.isEmpty()) {
        stashStack.push(tempStack.pop());
    }

    return true;
}