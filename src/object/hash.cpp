#include "hash.h"
using namespace std;

string hashObject(string filename, bool write) {
    ifstream inputFile(filename, ios::binary);
    string content;
    content.assign(istreambuf_iterator<char>(inputFile), istreambuf_iterator<char>());
    string uncompressedContent = "blob ";
    uncompressedContent.append(to_string(filesystem::file_size(filename)));
    uncompressedContent.push_back('\0');
    uncompressedContent.append(content);
    vector<unsigned char> fileVec(uncompressedContent.begin(), uncompressedContent.end());
    unsigned char hashBytes[SHA_DIGEST_LENGTH];
    SHA1(fileVec.data(), fileVec.size(), hashBytes);
    ostringstream oss;
    oss << hex << setfill('0');
    for (int i = 0; i < SHA_DIGEST_LENGTH; i++) {
        oss << std::setw(2) << (int)hashBytes[i];
    }
    string hash = oss.str();

    filesystem::path cwd = filesystem::current_path();
    filesystem::path folder = cwd / ".minigit" / "objects" / hash.substr(0, 2);
    filesystem::path filePath = folder / hash.substr(2);
    
    if (write) {
        filesystem::create_directories(folder);
        if (!compressToFile(uncompressedContent, filePath.string())) {
            throw runtime_error("Compression failed.");
        }
    }
    inputFile.close();
    return hash;
}