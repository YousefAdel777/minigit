#include "commands.h"

void init(string path) {
    Repository repo(path, true); 
    if (filesystem::exists(repo.getWorktree())) {
        if (!filesystem::is_directory(repo.getWorktree())) {
            throw runtime_error(path + " is not a directory!");
        }
        
        if (filesystem::exists(repo.getDir())) {
            if (!filesystem::is_empty(repo.getDir())) {
                throw runtime_error(path + " is not empty (it contains a .git directory)!");
            }
        }
        
    } 
    else {
        filesystem::create_directories(repo.getWorktree());
    }

    if (!filesystem::exists(repo.getDir())) {
        filesystem::create_directory(repo.getDir());
    }

    filesystem::create_directories(repo.getDir() + "/branches");
    filesystem::create_directories(repo.getDir() + "/objects");
    filesystem::create_directories(repo.getDir() + "/refs/tags");
    filesystem::create_directories(repo.getDir() + "/refs/heads");

    string descriptionPath = repo.getDir() + "/description";
    ofstream descFile(descriptionPath);
    if (descFile.is_open()) {
        descFile << "Unnamed repository; edit this file 'description' to name the repository.\n";
        descFile.close();
    } 
    else {
        throw runtime_error("Failed to create " + descriptionPath);
    }

    string headPath = repo.getDir() + "/HEAD";
    ofstream headFile(headPath);
    if (headFile.is_open()) {
        headFile << "ref: refs/heads/main\n";
        headFile.close();
    } 
    else {
        throw runtime_error("Failed to create " + headPath);
    }
    string configPath = repo.getDir() + "/config";
    writeConfig(configPath, repo.getDefaultConfig());
}

void catFile(string hash, bool typeOnly) {
    unique_ptr<Object> object = ObjectFactory::createObject(hash);
    if (typeOnly) {
        cout << object->getType();
    }
    else {
        cout << object->getContent();
    }
}

void hashObject(string filePath, bool write) {
    unique_ptr<Object> object = ObjectFactory::createObjectFromFile(filePath);
    string hash = object->getHash();
    if (write) {
        string filePath = getObjectFilePath(hash);
        string dirName = getObjectDir(hash);
        filesystem::create_directories(dirName);
        if (!compressToFile(object->serialize(), filePath)) {
            throw runtime_error("Compression failed.");
        }
    }
    cout << hash;
}

void lsTree(string treeHash, bool nameOnly, bool isRecursive, string prefix) {
    if (treeHash == "HEAD") {
        string headHash = getHEADHash();
        unique_ptr<Object> object = ObjectFactory::createObject(headHash);
        Commit * commit = dynamic_cast<Commit*>(object.get());
        treeHash = commit->getTree();
    }
    unique_ptr<Object> objectPtr = ObjectFactory::createObject(treeHash);
    Tree * tree = dynamic_cast<Tree*>(objectPtr.get());
    for (TreeEntry entry : tree->getEntries()) {
        string res = "";
        if (isRecursive && entry.getObjectType() == ObjectType::TREE) {
            string newPrefix = prefix == "" ?  entry.getName() : prefix + "/" + entry.getName();
            lsTree(entry.getHash(), nameOnly, isRecursive, newPrefix);
        }
        else {
            if (!nameOnly) {
                string mode = entry.getMode();
                string type = entry.getType();
                if (mode.size() < 6) {
                    mode.insert(0, 6 - mode.size(), '0');
                }
                res.append(mode + " " + type + " " + entry.getHash());
                res.append("\t");
            }
            string entryPath = prefix == "" ?  entry.getName() : prefix + "/" + entry.getName();
            res.append(entryPath);
            cout << res << "\n";
        }
    }
}

void logCommits(string commitHash, set<string> &seen, bool oneline, bool isGraph) {
    if (commitHash == "HEAD") {
        commitHash = getHEADHash();
    }
    if (seen.count(commitHash)) {
        return;
    }
    seen.insert(commitHash);
    unique_ptr<Object> object = ObjectFactory::createObject(commitHash);
    Commit * commit = dynamic_cast<Commit *>(object.get());
    vector<string> parents = commit->getParents();
    string head = commitHash == getHEADHash() ? " (HEAD)" : "";
    if (oneline) {
        string message = commit->getMessage();
        size_t pos = message.find('\n');
        if (pos != string::npos) message = message.substr(0, pos);
        if (isGraph) cout << "* ";
        cout << commitHash.substr(0, 7) << " " << message;
        cout << head << "\n";
    }
    else {
        if (isGraph) {
            cout << "* commit " << commitHash << head << "\n";
            cout << "| Author: " << commit->getAuthor() << "\n";
            cout << "| Date: " << formatDate(commit->getCommitterTime().timestamp, commit->getCommitterTime().timezone) << "\n|\n";
            cout << "| \t" << commit->getMessage() << "\n";
        }
        else {
            cout << "commit " << commitHash << head << "\n";
            cout << "Author: " << commit->getAuthor() << "\n";
            cout << "Date: " << formatDate(commit->getCommitterTime().timestamp, commit->getCommitterTime().timezone) << "\n\n";
            cout << "\t" << commit->getMessage() << "\n";
        }
    }
    for (string &parent : parents) {
        logCommits(parent, seen, oneline, isGraph);
    }
}

void checkout(string target, vector<string> paths) {
    string treeHash;
    if (isBranch(target)) {
        
    }
    else if (target == "HEAD") {
        string headHash = getHEADHash();
        unique_ptr<Object> object = ObjectFactory::createObject(headHash);
        Commit * commit = dynamic_cast<Commit*>(object.get());
        treeHash = commit->getTree();
    }
    else {
        unique_ptr<Object> object = ObjectFactory::createObject(target);
        Commit * commit = dynamic_cast<Commit*>(object.get());
        treeHash = commit->getTree();
    }
    filesystem::path repoDirPath(findRepo(".").getDir());
    filesystem::path headPath = repoDirPath / filesystem::path("HEAD");
    ofstream headFile(headPath);
    if (!headFile.is_open()) {
        throw runtime_error("Cannot open .git/HEAD");
    }
    string headContent;
    headFile.close();
    if (paths.empty()) {
        
    }
    else {
        
    }
}