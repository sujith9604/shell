#include <iostream>
#include <string>
#include <vector>
#include <cstring>
#include <sstream>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <cstdlib>

#define CUSTOM_CALL_PATHS "./buildlibs"

using namespace std;

vector<string> readShellAndTokenize() {
    cout << "shell@sujith>> ";

    string line;
    if (!getline(cin, line)) {
        cout << "\nExiting shell@sujith...\n";
        exit(0);
    }

    vector<string> words;
    stringstream ss(line);
    string word;

    while (ss >> word) {
        words.push_back(word);
    }

    return words;
}

int lsh_launch(const vector<string>& args) {
    if (args.empty()) {
        cerr << "shell@sujith: no command provided\n";
        return 1;
    }

    pid_t pid = fork();

    if (pid == -1) {
        perror("shell@sujith fork");
        return 0;
    }

    if (pid == 0) {
        vector<char*> argv;
        argv.reserve(args.size() + 1);
        for (const auto& arg : args)
            argv.push_back(const_cast<char*>(arg.c_str()));
        argv.push_back(nullptr);

        string customPath = string(CUSTOM_CALL_PATHS) + args[0];
        if (access(customPath.c_str(), X_OK) == 0) {
            execv(customPath.c_str(), argv.data());
            perror("shell@sujith execv");
            _exit(EXIT_FAILURE);
        }

        execvp(argv[0], argv.data());
        cerr << "shell@sujith: command not found: " << argv[0] << endl;
        _exit(EXIT_FAILURE);
    }

    int status;
    do {
        waitpid(pid, &status, WUNTRACED);
    } while (!WIFEXITED(status) && !WIFSIGNALED(status));

    return 1;
}

bool findStringInExitTokens(const string& inputWord, const vector<string>& exitTokens) {
    int low = 0;
    int high = static_cast<int>(exitTokens.size()) - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (inputWord == exitTokens[mid]) return true;
        else if (inputWord < exitTokens[mid]) high = mid - 1;
        else low = mid + 1;
    }
    return false;
}

int main() {
    vector<string> exitTokens = {"\\e", "\\q", "exit", "quit"}; // must be sorted
    vector<string> tokenizedInputWords;
    bool isExitToken = false;

    while (true) {
        tokenizedInputWords = readShellAndTokenize();

        if (tokenizedInputWords.empty()) {
            continue;
        }

        isExitToken = findStringInExitTokens(tokenizedInputWords[0], exitTokens);
        if (isExitToken) {
            cout << "Goodbye!\n";
            break;
        }

        lsh_launch(tokenizedInputWords);
    }

    return 0;
}
