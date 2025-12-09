#pragma once

#include <iostream>
#include <vector>
#include <openssl/sha.h>
#include <string>
#include <sstream>
#include <iomanip>
#include <map>
#include <fstream>
#include "../repository/repository.h"
#include <filesystem>

std::vector<std::string> split(const std::string& s, const std::string& delimiter);

std::string hexlify(unsigned char* hashBytes, size_t length);

std::string unhexlify(const std::string& hex);

void writeConfig(const std::string& filePath, const std::map<std::string, std::map<std::string, std::string>>& config);

std::string getObjectDir(std::string hash);

std::string getObjectFilePath(std::string hash);

Repository findRepo(std::string path);

std::string formatDate(long long timestamp, std::string timezone);

std::string getHEADHash();

std::map<std::string, std::vector<std::string>> parseArgs(int argc, char * argv[]);

bool isBranch(std::string branchName);