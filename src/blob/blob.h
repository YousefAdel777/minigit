#pragma once

#include <iostream>
#include "../lib/lib.h"
#include <filesystem>
#include "../object/object.h"
#include "../compression/compression.h"
using namespace std;

class Blob : public Object {
    
public:

    Blob(string hash);
    Blob();
    string serialize();
    void deserialize(string data);

};