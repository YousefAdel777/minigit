#pragma once

#include "object.h"
#include <iostream>
#include <memory>
#include "../tree/tree.h"
#include "../blob/blob.h"
#include "../commit/commit.h"
using namespace std;

class ObjectFactory {

public:
    static unique_ptr<Object> createObjectFromFile(const string& filePath);
    static unique_ptr<Object> createObject(const ObjectType& objectType);
    static unique_ptr<Object> createObject(const string& objectType);
};