#include "cat.h"
using namespace std;

string catFile(string objectHash) {
    string dirName = objectHash.substr(0, 2);
    string fileName = objectHash.substr(2);
    ifstream file(".minigit/objects/" + dirName + "/" + fileName, ios::binary);
    if (file.is_open()) {
        string fileContent;
        vector<unsigned char> compressedData((istreambuf_iterator<char>(file)), {});
        file.close();
        uLongf decompressedSize = 8192;
        vector<unsigned char> decompressed(decompressedSize);
        int res = uncompress(decompressed.data(), &decompressedSize, compressedData.data(), compressedData.size());
        if (res != Z_OK) {
            throw runtime_error("Decompression failed.");
        }
        string decompressedStr(reinterpret_cast<const char *>(decompressed.data()), decompressedSize);
        int nullPos = decompressedStr.find('\0');
        if (nullPos == string::npos) {
            throw runtime_error("Invalid blob format.");
        }
        return decompressedStr.substr(nullPos + 1);
    }
    else {
        throw runtime_error("Failed to find file.");
    }
}