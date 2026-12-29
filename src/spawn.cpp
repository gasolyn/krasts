#include <string>
#include <sys/wait.h>
#include <unistd.h>

void spawn(const std::string& command) {
    int pid = fork();
    if (pid == 0) {
        if (fork() == 0) {
            execlp("sh", "sh", "-c", command.c_str(), nullptr);
            _exit(1);
        } else {
            _exit(0);
        }
    }
    if (pid > 0) {
        waitpid(pid, nullptr, 0);
    }
}
