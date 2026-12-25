#include "InitManager.h"
#include "StagingArea.h"
#include "StagingStorage.h"
#include "StashManager.h"
#include "StashStorage.h"
#ifndef COMMANDHANDLER_H
#define COMMANDHANDLER_H
#include <string>
using std::string;
class CommandHandler {
public:
	CommandHandler();
    void run();
    void executeCommand(const string& command);
private:
	InitManager initManager;
	StagingArea stagingArea;
	StagingStorage stagingStorage;
	StashManager stashManager;
	StashStorage stashStorage;
    void Init();
    void Add(const string& filePath);
    void Status();
    void Stash();
    void StashPop();
};

#endif