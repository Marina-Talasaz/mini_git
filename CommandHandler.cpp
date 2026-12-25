#include <iostream>
#include <string>
#include "CommandHandler.h"
#include <sstream>
#include <filesystem>
#include <fstream>
#include <iterator>
namespace fs = std::filesystem;
using namespace std;
using std::endl;
using std::cout;
CommandHandler::CommandHandler() : stagingStorage(".minigit/staging.dat"),stashStorage(".minigit/stash.dat") {
    if (initManager.isInitialized(".")) {
    	if (fs::exists(".minigit/staging.dat")) {
        if(!stagingStorage.load(stagingArea))
        cout<<"Failed to load stagin data."<<endl;
    }
    if(fs::exists(".minigit/stash.dat")){
    if(stashStorage.load(stashManager.getStashStack()))
    cout<<"Failed to load stash data."<<endl;
	}
}
}
void CommandHandler::run() {
    string input;
    int sw;
    while (true) {
    	sw=1;
        cout << "> ";
        getline(cin, input);
        if (input == "exit")break;
        if (input.empty())sw=0;
        if(sw==1)executeCommand(input);
    }
}
void CommandHandler::executeCommand(const string& input) {
    stringstream s(input);
    string program;
    string command;
    s >> program;
    s >> command;
    if (program != "minigit") {
        cout << "Invalid program!" << endl;
        return;
    }
    if (command == "init") {
        Init();
    }
    else if (command == "add") {
        string filePath;
        getline(s>>ws,filePath);
        if (filePath.empty()) {
            cout << "Did not added the file path! " << endl;
            return;
        }
     Add(filePath);
    }
    else if (command == "status") {
       Status();
    }
    else if (command == "stash") {
        string operation;
        s >> operation;
        if (operation == "pop") {
            StashPop();
        }
        else if(operation.empty()) {
            Stash();
        }
        else cout<<"Invalid stash operation!"<<endl;
    }
 else {
        cout << "Invalid command!" << endl;
    }
}
void CommandHandler::Init() {
    initManager.initialize(".");
}
void CommandHandler::Add(const string& filePath) {
    bool success;
    bool saved;
    if (!initManager.isInitialized(".")) {
        cout << "Repository is not initialized." << endl;
        return;
    }
    if (!fs::exists(filePath) || !fs::is_regular_file(filePath)) {
        cout << "File does not exist." << endl;
        return;
    }
    FileInfo file;
    file.filePath = fs::absolute(filePath).string();
    file.fileName = fs::path(filePath).filename().string();
    file.size = fs::file_size(filePath);
    ifstream input(filePath, ios::binary);
    if (!input) {
        cout << "Failed to open file." << endl;
        return;
    }
    file.content.assign((istreambuf_iterator<char>(input)),istreambuf_iterator<char>());
success = stagingArea.addFile(file);
 saved = stagingStorage.save(stagingArea);
if (!saved) {
    cout << "Failed to save staging data." << endl;
    return;
}
 cout<<"Saved staging data."<<endl;
if (success)
    cout << "File added to staging area." << endl;
else
    cout << "Updated existing file." << endl;
}
void CommandHandler::Status() {
	    if (!initManager.isInitialized(".")) {
        cout << "Repository is not initialized." << endl;
        return;
    }
    stagingArea.displayStatus();
}
void CommandHandler::Stash() {
	bool stagingSaved,stashSaved;
    if (!initManager.isInitialized(".")) {
        cout << "Repository is not initialized." << endl;
        return;
    }	
    if (stagingArea.isEmpty()) {
        cout << "Staging area is empty." << endl;
    }
    else{
    stashManager.stash(stagingArea);
     stagingSaved = stagingStorage.save(stagingArea);
     stashSaved = stashStorage.save(stashManager.getStashStack());
    if (!stagingSaved || !stashSaved) {
        cout << "Failed to save stash data." << endl;
    }
    else
    cout << "Stash saved successfully." << endl;
}
}
void CommandHandler::StashPop() {
	bool success,stagingSaved,stashSaved;
    if (!initManager.isInitialized(".")) {
        cout << "Repository is not initialized." << endl;
        return;
    }	
    if (stashManager.isEmpty()) {
        cout << "stash is empty." << endl;
        return;
    }
    success = stashManager.stashPop(stagingArea);
    if (!success) {
        cout << "Failed to restore stash to stagin area." << endl;
        return;
    }
    stagingSaved = stagingStorage.save(stagingArea);
    stashSaved = stashStorage.save(stashManager.getStashStack());
    if (!stagingSaved || !stashSaved) {
        cout << "Failed to save restored data." << endl;
    }
    else cout << "Stash restored successfully." << endl;
}


