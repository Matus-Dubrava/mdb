#include <memory>
#include <string_view>
#include <sys/types.h>
#include <sys/wait.h>
#include <iostream>
#include <unistd.h>
#include <sys/ptrace.h>
#include <string>
#include <vector>
#include <algorithm>
#include <sstream>
#include <libmdb/libmdb.hpp>
#include <libmdb/process.hpp>
#include <libmdb/error.hpp>
#include <editline/readline.h>

namespace {
std::unique_ptr<mdb::process> attach(int argc, const char** argv) {
    pid_t pid = 0;

    // handle case where program is passed by PID
    if (argc == 3 && argv[1] == std::string_view("-p")) {
        pid = std::atoi(argv[2]);
        return mdb::process::attach(pid);
        // handle case where program is passed by name
    } else {
        const char* program_path = argv[1];
        return mdb::process::launch(program_path);
    }
}

std::vector<std::string> split(std::string_view str, char delimiter) {
    std::vector<std::string> out{};
    std::stringstream ss{std::string{str}};
    std::string item;

    while (std::getline(ss, item, delimiter)) {
        out.push_back(item);
    }

    return out;
}

bool is_prefix(std::string_view str, std::string_view of) {
    if (str.size() > of.size()) {
        return false;
    }

    return std::equal(str.begin(), str.end(), of.begin());
}

void resume(pid_t pid) {
    if (ptrace(PTRACE_CONT, pid, nullptr, nullptr) < 0) {
        std::cerr << "couldn't continue\n";
        std::exit(-1);
    }
}

void wait_on_signal(pid_t pid) {
    int wait_status;
    int options = 0;

    if (waitpid(pid, &wait_status, options) < 0) {
        std::perror("waitpid failed");
        std::exit(-1);
    }
}

void print_stop_reason(mdb::process& process, mdb::stop_reason reason) {
    std::cout << "Process" << process.pid() << ' ';

    switch (reason.reason) {
        case mdb::process_state::exited:
            std::cout << "exited with status: "
                      << static_cast<int>(reason.info);
            break;
        case mdb::process_state::terminated:
            std::cout << "terminated with signal: "
                      << static_cast<int>(reason.info);
            break;
        case mdb::process_state::stopped:
            std::cout << "stopped with signal: "
                      << static_cast<int>(reason.info);
            break;
    }
    std::cout << std::endl;
}

void handle_command(std::unique_ptr<mdb::process>& process,
                    std::string_view line) {
    auto args = split(line, ' ');
    auto command = args[0];

    if (is_prefix(command, "continue")) {
        process->resume();
        auto reason = process->wait_on_signal();
        print_stop_reason(*process, reason);

    } else {
        std::cerr << "unknown command\n";
    }
}

void main_loop(std::unique_ptr<mdb::process>& process) {
    char* line = nullptr;
    while ((line = readline("mdb> ")) != nullptr) {
        std::string line_str;

        if (line == std::string_view("")) {
            free(line);
            if (history_length > 0) {
                line_str = history_list()[history_length - 1]->line;
            }
        } else {
            line_str = line;
            add_history(line);
            free(line);
        }

        if (!line_str.empty()) {
            try {
                handle_command(process, line_str);
            } catch (const mdb::error& err) {
                std::cout << err.what() << "\n";
            }
        }
    }
}
}  // namespace

int main(int argc, const char** argv) {
    if (argc == 1) {
        std::cerr << "No arguments provided\n";
        return -1;
    }

    try {
        auto process = attach(argc, argv);
        main_loop(process);
    } catch (mdb::error& err) {
        std::cout << err.what() << "\n";
    }

    std::cout << "hello\n";
}