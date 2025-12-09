#pragma once

#include "../object/object.h"
#include "../object/ObjectFactory.h"
#include "../tree/tree.h"
#include "../blob/blob.h"
#include "../repository/repository.h"
#include "../lib/lib.h"
#include <string>
#include <sstream>
#include <iostream>
#include <functional>


void init(std::string filePath);

void catFile(std::string blobHash, bool typeOnly);

void hashObject(std::string filename, bool write);

void lsTree(std::string treeHash, bool nameOnly, bool isRecursive, std::string prefix = "");

void logCommits(std::string commitHash, std::set<string> &seen, bool oneline, bool isGraph);

void checkout(std::string commitHash, std::vector<std::string> paths);