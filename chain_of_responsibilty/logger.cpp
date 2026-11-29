#include <iostream>
#include <string>

struct Logger {
    std::string name;
    int level;
    Logger* next = nullptr;

    void log(int msgLevel, const std::string& msg) const {
        if (msgLevel >= level) 
            std::cout << name << ": " << msg << "\n";
        if (next) 
            next->log(msgLevel, msg);
    }
};

int main() {
    Logger email{"Email", 3};
    Logger file{"File", 2, &email};
    Logger console{"Console", 1, &file};

    console.log(1, "App started");
    console.log(3, "Disk full");

    return 0;
}