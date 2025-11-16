#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <zlib.h>
#include <vector>
#include <openssl/sha.h>
#include "./compression/compression.h"
#include "./object/hash.h"
#include "./object/cat.h"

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

    if (command == "init") {
        try {
            filesystem::create_directory(".minigit");
            filesystem::create_directory(".minigit/objects");
            filesystem::create_directory(".minigit/refs");

            ofstream headFile(".minigit/HEAD");
            if (headFile.is_open()) {
                headFile << "ref: refs/heads/main\n";
                headFile.close();
            } else {
                cerr << "Failed to create .minigit/HEAD file.\n";
                return EXIT_FAILURE;
            }

            cout << "Initialized git directory\n";
        } catch (const filesystem::filesystem_error& e) {
            cerr << e.what() << '\n';
            return EXIT_FAILURE;
        }
    }
    else if (command == "cat-file") {
        if (argc < 4) {
            cerr << "Unknown command " << command << '\n';
        }
        string objectHash = argv[3];
        try {
            cout << catFile(objectHash);
        }
        catch (const exception& e) {
            cerr << e.what() << '\n';
            return EXIT_FAILURE;
        }

    }
    else if (command == "hash-object") {
        if (argc < 3) {
            return EXIT_FAILURE;
        }
        string filename = argc == 3 ? argv[2] : argv[3];
        bool write = argc > 3 && strcmp(argv[2], "-w") == 0;
        try {
            cout << hashObject(filename, write);
        }
        catch (const exception& e) {
            cout << e.what() << "\n";
            return EXIT_FAILURE;
        }
    }
    else if (command == "ls-tree") {
        
    }
    else {
        cerr << "Unknown command " << command << '\n';
        return EXIT_FAILURE;
    }
    
    return EXIT_SUCCESS;
}
