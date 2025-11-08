#include <iostream>
#include <stack>
#include <sstream>
#include <vector>
#include <string>
#include "../libs/utils.h"

using namespace std;

void processPath(vector<string> &pathStack, string path) {
    stringstream ss;
    string token;

    ss.str(path);
    ss.clear();

    while (getline(ss, token, '/')) {
        if (token.empty() || token == ".") {
            continue;
        } else if (token == "..") {
            if (!pathStack.empty()) {
                pathStack.pop_back();
            }
        } else if (token == "~") {
            pathStack.clear();
            pathStack.push_back("home");
            pathStack.push_back("user");
        } else {
            pathStack.push_back(token);
        }
    }
}

string resolvePath(string absolutePath, string relativePath) {
    vector<string> pathStack;

    processPath(pathStack, absolutePath);

    if (!relativePath.empty() && relativePath[0] == '/') {
        pathStack.clear();
    }

    processPath(pathStack, relativePath);

    if (pathStack.empty()) {
        return "/";
    }

    string result;
    result.reserve(absolutePath.size() + relativePath.size());

    for (size_t i = 0; i < pathStack.size(); ++i) {
        result += "/" + pathStack[i];
    }

    return result;
}
