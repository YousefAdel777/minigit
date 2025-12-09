#include "commit.h"
using namespace std;

Commit::Commit(string hash): Object(hash, ObjectType::COMMIT) {};
Commit::Commit(): Object(ObjectType::COMMIT) {};

string Commit::serialize() {
    string result = "";
    string message = "";
    for (pair<string, string> &entry : kvlm) {
        string key = entry.first;
        string value = entry.second;
        if (key == "") {
            message = value;
            continue;
        }
        size_t pos = 0;
        while ((pos = value.find("\n", pos)) != string::npos) {
            value.replace(pos, 1, "\n ");
            pos += 2;
        }
        result += key + " " + value + "\n";
    }
    result += "\n" + message;
    return result;
}

void Commit::deserialize(string data) {
    content = data;
    kvlmDeserialize(data, 0);
}

void Commit::kvlmDeserialize(const string &data, int start) {
    int spacePos = content.find(" ", start);
    int newLinePos = content.find('\n', start);
    if (spacePos == string::npos || newLinePos < spacePos) {
        assert(newLinePos == start);
        message = content.substr(start + 1);
        kvlm.push_back({ "", message });
        return;
    }
    string key = content.substr(start, spacePos - start);
    int end = start;
    while (true) {
        end = content.find("\n", end + 1);
        if (end + 1 >= content.size() || content[end + 1] != ' ') {
            break;
        }
    }
    string value = content.substr(spacePos + 1, end - (spacePos + 1));
    size_t pos = 0;
    while ((pos = value.find("\n ", pos)) != string::npos) value.replace(pos, 2, "\n");
    if (key == "tree") {
        tree = value;
    }
    else if (key == "parent") {
        parents.push_back(value);
    }
    else if (key == "committer") {
        parsePersonField(value, author, committerTime.timestamp, committerTime.timezone);
    }
    else if (key == "author") {
        parsePersonField(value, author, authorTime.timestamp, authorTime.timezone);
    }
    kvlm.push_back({ key, value });
    kvlmDeserialize(data, end + 1);
}

vector<pair<string, string>> Commit::getKvlm() {
    return kvlm;
}

string Commit::getCommitter() {
    return committer;
}

string Commit::getAuthor() {
    return author;
}

GitTime Commit::getAuthorTime() {
    return authorTime;
}

GitTime Commit::getCommitterTime() {
    return committerTime;
}

string Commit::getMessage() {
    return message;
}

string Commit::getTree() {
    return tree;
}

vector<string> Commit::getParents() {
    return parents;
}

void Commit::parsePersonField(const string &value, string &name, long long &timestamp, string &timezone) {
    size_t lt = value.find('<');
    size_t gt = value.find('>');
    string email = value.substr(lt + 1, gt - lt - 1);
    name = value.substr(0, lt - 1) + "<" + email += ">";

    string rest = value.substr(gt + 2);
    size_t space = rest.find(' ');
    timestamp = stoll(rest.substr(0, space));
    timezone = rest.substr(space + 1);
}
