#include <iostream>
#include <zlib.h>
#include <vector>
#include <fstream>
using namespace std;


bool compressToFile(string content, string filePath);
bool uncompressFile(string fiilePath);