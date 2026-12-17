#include <iostream>
#include <cstdio>
#include <dirent.h>
#include <vector>

using namespace std;

vector<string> listDir(const char* path) {
    vector<string> names;

    DIR* dp = opendir(path);
    if (dp == nullptr) {
        perror(path);
        return names;
    }

    while (dirent* entry = readdir(dp)) {
        string name = entry->d_name;
        if (name == "." || name == "..") {
            continue;
        }
        string fullPath = string(path) + "/" + name;

        if (entry->d_type == DT_DIR) {
            for (string item : listDir(fullPath.c_str())) {
                names.push_back("  " + item);
            }
        } else {
        names.push_back(entry->d_name);
    }
}
    closedir(dp);
    return names;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("usage: %s path\n", argv[0]);
        return 1;
    }

    vector<string> names = listDir(argv[1]);

    for (string name: names) {
        if (name == "." || name == "..") {
            continue;
        }
        cout << name << endl;
    }

    return 0;
}