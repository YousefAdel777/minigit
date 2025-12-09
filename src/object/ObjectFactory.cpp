#include "ObjectFactory.h"

// unique_ptr<Object> ObjectFactory::createObject(const ObjectType& objectType, const string& hash) {
//     switch (objectType) {
//         case BLOB: {
//                 unique_ptr<Blob> blobPtr =  make_unique<Blob>(hash);
//                 blobPtr->deserialize();
//                 return blobPtr;
//             }
//         case TREE: {
//             unique_ptr<Tree> treePtr =  make_unique<Tree>(hash);
//             treePtr->deserialize();
//             return treePtr;
//         }
//         default:
//             throw runtime_error("Invalid object type");
//     }
// }

unique_ptr<Object> ObjectFactory::createObject(const ObjectType& objectType)  {
    switch (objectType) {
        case BLOB:
            return make_unique<Blob>();
        case TREE:
            return make_unique<Tree>();
        default:
            throw runtime_error("Invalid object type");
    }
}

unique_ptr<Object> ObjectFactory::createObject(const string& hash)  {
    string decompressedContent = decompressFile(getObjectFilePath(hash));
    int spacePos = decompressedContent.find(" ");
    int nullPos = decompressedContent.find('\0');
    if (spacePos == string::npos || nullPos == string::npos) {
        throw runtime_error("Invalid object format");
    }
    unique_ptr<Object> object;
    string type = decompressedContent.substr(0, spacePos);
    string content = decompressedContent.substr(nullPos + 1);
    if (type == "blob") {
        object = make_unique<Blob>(hash);
    }
    else if (type == "tree") {
        object =  make_unique<Tree>(hash);
    }
    else if (type == "commit") {
        object = make_unique<Commit>(hash);
    }
    else if (type == "tag") {
        // obejct = make_unique<Tag>();
    }
    else {
        throw runtime_error("Invalid object type");
    }
    object->deserialize(content);
    return object;
}

unique_ptr<Object> ObjectFactory::createObjectFromFile(const string& filePath)  {
    string decompressedContent = decompressFile(filePath);
    int spacePos = decompressedContent.find(" ");
    int nullPos = decompressedContent.find('\0');
    if (spacePos == string::npos || nullPos == string::npos) {
        throw runtime_error("Invalid object format");
    }
    unique_ptr<Object> object;
    string type = decompressedContent.substr(0, spacePos);
    string content = decompressedContent.substr(nullPos + 1);
    if (type == "blob") {
        object = make_unique<Blob>();
    }
    else if (type == "tree") {
        object = make_unique<Tree>();
    }
    else if (type == "commit") {
        object = make_unique<Commit>();
    }
    else if (type == "tag") {
        // object = make_unique<Tag>();
    }
    else {
        throw runtime_error("Invalid object type");
    }
    object->deserialize(content);
    object->buildHash();
    return object;
}