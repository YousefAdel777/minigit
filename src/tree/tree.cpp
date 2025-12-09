#include "tree.h"

TreeEntry::TreeEntry(const string& name,
                    const string& mode,
                    const string& hash,
                    ObjectType objectType)
    : name(name), mode(mode), hash(hash), objectType(objectType) {}


string TreeEntry::getName() const { return name; }
string TreeEntry::getMode() const { return mode; }
string TreeEntry::getHash() const { return hash; }
string TreeEntry::getType() const {
    string res;
    if (mode.rfind("4", 0) == 0) res = "tree";
    else if (mode.rfind("16", 0) == 0) res = "commit";
    else if (mode.rfind("10", 0) == 0 || mode.rfind("12", 0) == 0) res = "blob"; 
    else {
        throw runtime_error("Invalid tree entry mode: " + mode);
    }
    return res;
}
ObjectType TreeEntry::getObjectType() const { return objectType; }

Tree::Tree(const string& hash): Object(hash, ObjectType::TREE) {};
Tree::Tree(): Object(ObjectType::TREE) {};

void Tree::addEntry(TreeEntry entry) {
    entries.push_back(entry);
}

void Tree::deserialize(string data) {
    // string data = decompressFile(getObjectFilePath(hash));
    // vector<TreeEntry> entries;
    // size_t pos = 0;

    // size_t nullPosHeader = data.find('\0');
    // if (nullPosHeader == string::npos)
    //     throw runtime_error("Invalid tree object header");
    // pos = nullPosHeader + 1;
    size_t pos = 0;

    while (pos < data.size()) {
        size_t space = data.find(' ', pos);
        if (space == string::npos) break;
        string mode = data.substr(pos, space - pos);

        size_t nullPos = data.find('\0', space);
        if (nullPos == string::npos) break;
        string filename = data.substr(space + 1, nullPos - space - 1);

        if (nullPos + 20 > data.size()) break;
        string sha1 = data.substr(nullPos + 1, 20);

        ObjectType objectType = mode == "40000" ? ObjectType::TREE : ObjectType::BLOB;
        TreeEntry entry(filename, mode, hexlify(reinterpret_cast<unsigned char*>(sha1.data()), SHA_DIGEST_LENGTH), objectType);
        addEntry(entry);
        pos = nullPos + 21;
    }
}

string Tree::serialize() {
    string result = "tree " + content.size();
    result.push_back('\0');
    sort(entries.begin(), entries.end());
    for (TreeEntry &entry : entries) {
        result += entry.getMode() + " ";
        result += entry.getName();
        result.push_back('\0');
        result += unhexlify(entry.getHash());
    }
    return result;
}

const vector<TreeEntry>& Tree::getEntries() const {
    return entries;
}