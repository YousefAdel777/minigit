#pragma once

#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <zlib.h>
#include <vector>
#include <openssl/sha.h>
#include "./compression/compression.h"
#include "../lib/lib.h"
#include "../object/object.h"
using namespace std;


class TreeEntry {
private:
    string name;
    string mode;
    string hash;
    ObjectType objectType;

public:
    TreeEntry(const string& name, const string& mode, const string& hash, ObjectType objectType);

    string getName() const;
    string getMode() const;
    string getHash() const;
    string getType() const;
    ObjectType getObjectType() const;

    bool operator<(const TreeEntry& entry) {
        string currentEntryName(name);
        string otherEntryName(entry.name);
        if (mode == "40000") currentEntryName += "/";
        if (entry.mode == "40000") otherEntryName += "/";
        return currentEntryName < otherEntryName;
    }
};

class Tree : public Object {
private:
    vector<TreeEntry> entries;

public:

    Tree(const string& hash);
    Tree();

    void addEntry(TreeEntry entry);

    string serialize();

    void deserialize(string data);

    const vector<TreeEntry>& getEntries() const;

};