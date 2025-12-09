#pragma once

#include <iostream>
#include "../object/object.h"
#include <map>
#include <vector>
#include <cassert>
#include "../time/time.h"

class Commit : public Object {

private:

    std::vector<std::pair<std::string, std::string>> kvlm;
    std::vector<std::string> parents;
    std::string author;
    std::string committer;
    std::string message;
    std::string tree;
    GitTime committerTime;
    GitTime authorTime;

public:
    Commit(std::string hash);
    Commit();
    std::string serialize();
    void deserialize(std::string data);
    void kvlmDeserialize(const std::string &data, int start);
    std::vector<std::pair<std::string, std::string>> getKvlm();
    std::vector<std::string> getParents();
    std::string getTree();
    std::string getCommitter();
    std::string getAuthor();
    std::string getMessage();
    GitTime getAuthorTime();
    GitTime getCommitterTime();
    void parsePersonField(const std::string &value, std::string &name, long long &timestamp, std::string &timezone);
};