#pragma once

#include <iostream>
#include <map>
#include "../INIReader/INIReader.h"

class Repository {

private:
    std::string worktree;
    std::string dir;
    INIReader configReader;

public:
    Repository(std::string path, bool force);
    
    std::string getWorktree();

    std::string getDir();

    INIReader getConfigReader();

    std::map<std::string, std::map<std::string, std::string>> getDefaultConfig();
};