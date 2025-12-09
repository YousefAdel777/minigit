#pragma once

#include <iostream>
#include <openssl/sha.h>
#include "../lib/lib.h"

enum ObjectType {
    BLOB, 
    TREE,
    COMMIT,
    TAG
};

class Object {

protected:
    std::string hash;
    ObjectType objectType;
    std::string content;
    std::string objectTypeStrings[4] = { "blob", "tree", "commit", "tag" };
    
public:
    Object(ObjectType objectType): objectType(objectType) {}
    Object(std::string hash, ObjectType objectType): hash(hash), objectType(objectType) {}

    std::string getHash() {
        return hash;
    }

    ObjectType getObjectType() {
        return objectType;
    }

    std::string getType() {
        return objectTypeStrings[objectType];
    }

    std::string getContent() {
        return content;
    }

    virtual ~Object() = default;

    virtual void deserialize(std::string data) = 0;

    virtual std::string serialize() = 0;

    std::string buildHash() {
        if (content == "") {
            throw std::runtime_error("No content to build hash from.");
        }
        std::string serializedContent = serialize();
        std::vector<unsigned char> fileVec(serializedContent.begin(), serializedContent.end());
        unsigned char hashBytes[SHA_DIGEST_LENGTH];
        SHA1(fileVec.data(), fileVec.size(), hashBytes);
        hash = hexlify(hashBytes, SHA_DIGEST_LENGTH);
        return hash;
    }

};