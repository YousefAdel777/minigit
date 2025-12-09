
#include "blob.h"

Blob::Blob(string hash): Object(hash, ObjectType::BLOB) {};

Blob::Blob(): Object(ObjectType::BLOB) {};

void Blob::deserialize(string data) {
    content = data;
}

// void Blob::buildHash() {
//     if (content == "") {
//         throw runtime_error("No content to build hash from.");
//     }
//     vector<unsigned char> fileVec(content.begin(), content.end());
//     unsigned char hashBytes[SHA_DIGEST_LENGTH];
//     SHA1(fileVec.data(), fileVec.size(), hashBytes);
//     hash = hexlify(hashBytes, SHA_DIGEST_LENGTH);
// }

// void Blob::buildContent(string filePath) {
//     ifstream inputFile(filePath, ios::binary);
//     string fileContent;
//     fileContent.assign(istreambuf_iterator<char>(inputFile), istreambuf_iterator<char>());
//     inputFile.close();
//     content = "blob " + content.size();
//     content.push_back('\0');
//     content.append(fileContent);
// }

string Blob::serialize() {
    string result = "blob " + content.size();
    result.push_back('\0');
    return result + content;
    // string filePath = getObjectFilePath(hash);
    // string dirName = getObjectDir(hash);
    // filesystem::create_directories(dirName);
    // if (!compressToFile(content, filePath)) {
    //     throw runtime_error("Compression failed.");
    // }
}