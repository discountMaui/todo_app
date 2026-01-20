//
// Created by BJ on 2026-01-17.
//

#include <iostream>
#include <string>
#include <vector>

struct Task {
    int id;
    bool completed;
    std::string title;
};

void print_banner();
void print_usage();
void cmd_list(const std::vector<Task>& tasks);
int cmd_add(std::vector<Task>& tasks, int argc, char* const argv[]);
std::string join_args(int argc, char* const argv[], const int start);

int main(int argc, char* argv[]) {
    std::vector<Task> tasks;

    if (argc == 1) {
        print_banner();
        print_usage();
        return 0;
    }

    const std::string cmd = argv[1];

    if (cmd == "help") { print_banner();print_usage();return 0; }
    if (cmd == "list") { cmd_list(tasks); return 0; }
    if (cmd == "add")  { return cmd_add(tasks, argc, argv); }

    std::cerr << "Unknown command: " << cmd << "\n";
    print_usage();
    return 1;
}

void print_banner() {
    std::cout << R"(

 _____         _        _____ _      ___
|_   _|__   __| | ___  | ____| |    |_ _|
  | |/ _ \ / _` |/ _ \ | |   | |     | |
  | | (_) | (_| | (_) || |___| |___  | |
  |_|\___/ \__,_|\___(_)_____|_____||___|

            T O D O   C L I

)";
}
void print_usage() {
    std::cout << "Usage:\n";
    std::cout << "\t- todo help\n";
    std::cout << "\t- todo add \"task\"\n";
    std::cout << "\t- todo list\n";
}
void cmd_list(const std::vector<Task>& tasks) {
    if (tasks.empty()) {
        std::cout << "No tasks found!\n";
        return;
    }
    for (int i = 0; i < tasks.size(); ++i) {
        std::cout << tasks[i].id << ":" << tasks[i].title << "\n";
    }
}
int cmd_add(std::vector<Task>& tasks, int argc, char* const argv[]) {
    if (argc < 3) {
        std::cerr << "Error. missing task text.\n";
        return 1;
    }
    int new_id = tasks.size() + 1;
    bool completed = false;
    std::string task = join_args(argc, argv, 2);
    Task t{new_id,completed, task};
    tasks.push_back(t);
    std::cout << "Task " << task << " added successfully!\n";
    return 0;
}
std::string join_args(int argc, char* const argv[], const int start) {
    std::string out;
    for (int i = start; i < argc; ++i) {
        if (i > start) out += " ";
        out += argv[i];
    }
    return out;
}