#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdlib>

// Split input string into tokens
std::vector<std::string> tokenize(const std::string &input) {
    std::vector<std::string> tokens;
    std::istringstream stream(input);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

// Built-in command: change directory
void changeDirectory(const std::vector<std::string> &args) {
    if (args.size() < 2) {
        std::cerr << "cd: missing argument\n";
    } else if (chdir(args[1].c_str()) != 0) {
        perror("cd");
    }
}

// Execute external program
void executeCommand(const std::vector<std::string> &args) {
    if (args.empty()) return;

    // Convert args to char* array
    std::vector<char*> cargs;
    for (const auto &arg : args) {
        cargs.push_back(const_cast<char*>(arg.c_str()));
    }
    cargs.push_back(nullptr);

    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        if (execvp(cargs[0], cargs.data()) == -1) {
            perror("myshell");
        }
        exit(EXIT_FAILURE);
    } else if (pid > 0) {
        // Parent process waits
        int status;
        waitpid(pid, &status, 0);
    } else {
        perror("fork");
    }
}

int main() {
    std::string input;

    while (true) {
        // Print shell prompt
        char cwd[1024];
        getcwd(cwd, sizeof(cwd));
        std::cout << "myshell:" << cwd << "$ ";
        std::getline(std::cin, input);

        if (input.empty()) continue;

        auto args = tokenize(input);

        // Handle built-in commands
        if (args[0] == "exit") {
            break;
        } else if (args[0] == "cd") {
            changeDirectory(args);
        } else if (args[0] == "help") {
            std::cout << "Custom Shell in C++\n";
            std::cout << "Built-in commands: cd, exit, help\n";
            std::cout << "External commands supported via execvp\n";
        } else {
            executeCommand(args);
        }
    }

    return 0;
}
