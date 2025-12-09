#include "repository.h"
#include <filesystem>
using namespace std;

Repository::Repository(string path, bool force) {
    filesystem::path dirPath = filesystem::path(path) / ".git";
    filesystem::path configFilePath = dirPath / "config";
    this->worktree = path;
    this->dir = dirPath.string();
    if (!(force || filesystem::is_directory(dir))) {
        throw runtime_error("Not a git repository");
    }
    if (filesystem::exists(configFilePath)) {
        INIReader reader(configFilePath.string());
        if (reader.ParseError() < 0) {
            throw runtime_error("Could not load the config file.");
        }
        this->configReader = reader;
    }
    else if (!force) {
        throw runtime_error("");
    }
    if (!force) {
        int vers = configReader.GetInteger("core", "repositoryformatversion", 0);
        if (vers != 0) {
            throw runtime_error("Unsupported repositoryformatversion: " + to_string(vers));
        }
    }
}

string Repository::getWorktree() {
    return worktree;
}

string Repository::getDir() {
    return dir;
}

INIReader Repository::getConfigReader() {
    return configReader;
}

map<string, map<string, string>> Repository::getDefaultConfig() {
    map<string, map<string, string>> config;
    map<string, string> coreSection;
    coreSection["repositoryformatversion"] = "0";
    coreSection["filemode"] = "false";
    coreSection["bare"] = "false";
    config["core"] = coreSection;
    return config;
}