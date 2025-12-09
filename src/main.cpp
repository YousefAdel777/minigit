#include <iostream>
#include <filesystem>
#include <fstream>
#include "./commands/commands.h"
#include "./lib/lib.h"
using namespace std;

int main(int argc, char *argv[])
{
    cout << unitbuf;
    cerr << unitbuf;
    
    if (argc < 2) {
        cerr << "No command provided.\n";
        return EXIT_FAILURE;
    }
    
    string command = argv[1];
    try {
        if (command == "init") {
            string filePath = argc >= 3 ? argv[2] : ".";
            init(filePath);
            // filesystem::create_directory(".git");
            // filesystem::create_directory(".git/objects");
            // filesystem::create_directory(".git/refs");

            // ofstream headFile(".git/HEAD");
            // if (headFile.is_open()) {
            //     headFile << "ref: refs/heads/main\n";
            //     headFile.close();
            // } 
            // else {
            //     cerr << "Failed to create .git/HEAD file.\n";
            //     return EXIT_FAILURE;
            // }
            // cout << "Initialized git directory\n";
        }
        else if (command == "cat-file") {
            if (argc < 4) {
                cerr << "usage: minigit cat-file <object-hash>\n";
                return EXIT_FAILURE;
            }
            bool typeOnly = strcmp(argv[2], "-t") == 0;
            string objectHash = argv[3];
            catFile(objectHash, typeOnly);
        }
        else if (command == "hash-object") {
            if (argc < 3) {
                cerr << "usage: minigit hash-object [-w] <file>\n";
                return EXIT_FAILURE;
            }
            string filename = argc == 3 ? argv[2] : argv[3];
            bool write = argc > 3 && strcmp(argv[2], "-w") == 0;
            hashObject(filename, write);
        }
        else if (command == "ls-tree") {
            map<string, vector<string>> args = parseArgs(argc, argv);
            if (!args.contains("")) {
                cerr << "usage: minigit ls-tree [-r] [--name-only] <tree-hash>\n";
                return EXIT_FAILURE;
            }
            string treeHash = args[""].front();
            bool isRecursive = args.contains("-r");
            bool nameOnly = args.contains("--name-only");
            lsTree(treeHash, nameOnly, isRecursive);
        }
        else if (command == "write-tree") {
            // if (argc < ) {

            // }
            // writeTree();
        }
        else if (command == "checkout") {
            map<string, vector<string>> args = parseArgs(argc, argv);
            vector<string> paths = args["--"];
            string commitHash = args.contains("") ? args[""].front() : "HEAD";
            checkout(commitHash, paths);
        }
        else if (command == "log") {
            map<string, vector<string>> args = parseArgs(argc, argv);
            set<string> seen;
            string commitHash = args.contains("") ? args[""].front() : "HEAD";
            bool oneline = args.contains("--oneline");
            bool isGraph = args.contains("--graph");
            logCommits(commitHash, seen, oneline, isGraph);
        }
        else {
            cerr << "Unknown command " << command << '\n';
            return EXIT_FAILURE;
        }
    }
    catch (const exception& e) {
        cerr << e.what() << "\n";
        return EXIT_FAILURE;
    }


    return EXIT_SUCCESS;
}
