#include "lib.h"
using namespace std;

vector<string> split(const string& s, const string& delimiter) {
    if (delimiter.empty()) throw invalid_argument("Delimiter cannot be empty");
    vector<string> tokens;
    size_t pos = 0;
    string temp = s;
    while ((pos = temp.find(delimiter)) != string::npos) {
        tokens.push_back(temp.substr(0, pos));
        temp.erase(0, pos + delimiter.length());
    }
    tokens.push_back(temp);
    return tokens;
}

string hexlify(unsigned char* hashBytes, size_t length) {
    ostringstream oss;
    oss << hex << setfill('0');
    for (int i = 0; i < length; i++) {
        oss << std::setw(2) << (int)hashBytes[i];
    }
    return oss.str();
}

string unhexlify(const string& hex) {
    string out;
    out.reserve(hex.size() / 2);
    for (size_t i = 0; i < hex.size(); i += 2) {
        string byte_str = hex.substr(i, 2);
        unsigned int byte;
        istringstream iss(byte_str);
        iss >> std::hex >> byte;
        out.push_back(static_cast<unsigned char>(byte));
    }
    return out;
}

void writeConfig(const string& filePath, const map<string, map<string, string>>& config) {
    ofstream file(filePath);
    if (!file.is_open()) {
        throw runtime_error("Could not open file " + filePath + " for writing.");
    }

    for (const auto& section_pair : config) {
        const string& section_name = section_pair.first;
        const auto& keys = section_pair.second;
        file << "[" << section_name << "]\n";

        for (const auto& key_pair : keys) {
            const string& key = key_pair.first;
            const string& value = key_pair.second;
            file << key << " = " << value << "\n";
        }
        file << "\n";
    }
    file.close();
}

Repository findRepo(string path) {
    filesystem::path dirPath = filesystem::canonical(path);
    if (filesystem::is_directory(dirPath / ".git")) {
        return Repository(dirPath.string(), false);
    }
    filesystem::path parent = dirPath.parent_path();
    if (parent == dirPath) {
        throw runtime_error("No .git directory found in the path hierarchy.");
    }
    return findRepo(parent.string());
}


string getObjectFilePath(string hash) {
    filesystem::path repoDirName = filesystem::path(getObjectDir(hash));
    filesystem::path filename = filesystem::path(hash.substr(2));
    return (repoDirName / filename).string();
}

string getObjectDir(string hash) {
    filesystem::path repoPath = filesystem::path(findRepo(".").getDir());
    filesystem::path objectDirPath = repoPath / filesystem::path("objects") /  filesystem::path(hash.substr(0, 2));
    return objectDirPath.string();
}

string formatDate(long long timestamp, string timezone) {
    time_t t = timestamp;
    tm *lt = localtime(&t);
    char buffer[100];
    strftime(buffer, sizeof(buffer), "%a %b %d %H:%M:%S %Y", lt);
    return string(buffer) + " " + timezone;
}

string getHEADHash() {
    filesystem::path repoDirPath(findRepo(".").getDir());
    filesystem::path headPath = repoDirPath / filesystem::path("HEAD");
    ifstream headFile(headPath);
    if (!headFile.is_open()) {
        throw runtime_error("Cannot open .git/HEAD");
    }
    string headContent;
    getline(headFile, headContent);
    headFile.close();
    if (headContent.rfind("ref:", 0) == 0) {
        filesystem::path refPath =  repoDirPath / headContent.substr(5);
        ifstream refFile(refPath);
        if (!refFile.is_open()) {
            throw runtime_error("Cannot open " + refPath.string());
        }
        string hash;
        getline(refFile, hash);
        return hash;
    }
    return headContent;
}

map<string, vector<string>> parseArgs(int argc, char * argv[]) {
    map<string, vector<string>> result;
    for (int i = 2; i < argc; i++) {
        string arg = argv[i];
        if (arg.starts_with("--") || arg.starts_with("-")) {
            if (i + 1 < argc) {
                string value = argv[i + 1];
                if (!value.starts_with("--") && !value.starts_with("-")) {
                    result[argv[i]].push_back(argv[i + 1]);
                    i++;
                }
                else {
                    result[argv[i]].push_back("");
                }
            }
            else {
                result[argv[i]].push_back("");
            }
        }
        else {
            result[""].push_back(arg);
        }
    }
    return result;
}

bool isBranch(string branchName) {
    filesystem::path repoDirPath(findRepo(".").getDir());
    filesystem::path branchFilePath = repoDirPath / filesystem::path("/refs/heads") / filesystem::path(branchName);
    ofstream file(branchFilePath);
    return file.is_open();
}