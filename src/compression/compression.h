#pragma once

#include <iostream>
#include <zlib.h>
#include <vector>
#include <fstream>
using namespace std;


bool compressToFile(string content, string filePath);

string decompressFile(string fiilePath);

string getObjectFilePath(string hash);

string getObjectDir(string hash);