#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <filesystem>
#include <openssl/sha.h>
#include "../compression/compression.h"
using namespace std;

string hashObject(string filename, bool write);