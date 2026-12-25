#include "InitManager.h"
#include <filesystem>
#include <fstream>
#include <iostream>
namespace fs = std::filesystem;
using namespace std;
using std::cout;
using std::endl;

bool InitManager::initialize(const std::string& repositoryPath) {
    fs::path repoPath = fs::path(repositoryPath) / ".minigit";
    if (isInitialized(repositoryPath)) {
    	cout<<"Repository is already initialized."<<endl;
        return false;
    }

    try {
        fs::create_directories(repoPath / "staging");
        fs::create_directories(repoPath / "commits");
        fs::create_directories(repoPath / "stash");

        std::ofstream branchesFile(repoPath / "branches.dat");
        std::ofstream headFile(repoPath / "head.dat");
        std::ofstream undoFile(repoPath / "undo.dat");
        if (!branchesFile || !headFile || !undoFile) {
        	cout<<"Failed to create repository files."<<endl;
            return false;
        }
        branchesFile << "main\n";
        headFile << "main\n";
        cout << "Repository initialized successfully." << endl;
        return true;
    }
    catch (const fs::filesystem_error& e) {
    	cout<<"Failed to initialize the repository: "<<e.what()<<endl;
        return false;
    }
}

bool InitManager::isInitialized(const std::string& repositoryPath) const {
    fs::path repoPath = fs::path(repositoryPath) / ".minigit";
    bool ExistCheck= fs::exists(repoPath / "staging") && fs::exists(repoPath / "commits") && fs::exists(repoPath / "stash") &&
           fs::exists(repoPath / "branches.dat") && fs::exists(repoPath / "head.dat") && fs::exists(repoPath / "undo.dat");
    return ExistCheck;
}