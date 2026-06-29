#include "core/TaskManager.hpp"
#include "http/TaskRoutes.hpp"

#include <crow.h>

#include <cstdlib>
#include <iostream>
#include <string>

struct ServerConfig {
    std::string host = "127.0.0.1";
    uint16_t port = 8080;
    bool seedDemoData = false;
    bool helpRequested = false;
};

static void printUsage() {
    std::cout
        << "Usage: task-monitor [options]\n\n"
        << "Options:\n"
        << "  --host <address>     Bind address, defaults to 127.0.0.1\n"
        << "  --port <number>      HTTP port, defaults to 8080\n"
        << "  --seed-demo          Create a few demo tasks on startup\n"
        << "  --help, -h           Show this help message\n";
}

static bool readValue(int& index, int argc, char* argv[], std::string& value) {
    if (index + 1 >= argc) {
        return false;
    }

    value = argv[++index];
    return true;
}

static bool parseArgs(int argc, char* argv[], ServerConfig& config) {
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        std::string value;

        if (arg == "--help" || arg == "-h") {
            printUsage();
            config.helpRequested = true;
            return true;
        }
        if (arg == "--seed-demo") {
            config.seedDemoData = true;
        }
        else if (arg == "--host" && readValue(i, argc, argv, value)) {
            config.host = value;
        }
        else if (arg == "--port" && readValue(i, argc, argv, value)) {
            int parsedPort = std::atoi(value.c_str());
            if (parsedPort <= 0 || parsedPort > 65535) {
                std::cerr << "Invalid port: " << value << "\n";
                return false;
            }
            config.port = static_cast<uint16_t>(parsedPort);
        }
        else if (arg.rfind("--host=", 0) == 0) {
            config.host = arg.substr(7);
        }
        else if (arg.rfind("--port=", 0) == 0) {
            int parsedPort = std::atoi(arg.substr(7).c_str());
            if (parsedPort <= 0 || parsedPort > 65535) {
                std::cerr << "Invalid port: " << arg.substr(7) << "\n";
                return false;
            }
            config.port = static_cast<uint16_t>(parsedPort);
        }
        else {
            std::cerr << "Unknown option: " << arg << "\n";
            printUsage();
            return false;
        }
    }

    return true;
}

static void seedDemoTasks(TaskManager& taskManager) {
    int importTask = taskManager.createTask("Import report", "Waiting for source file");
    int emailTask = taskManager.createTask("Send email batch", "Preparing recipients");
    taskManager.startTask(importTask, 20, "Reading rows");
    taskManager.startTask(emailTask, 0, "SMTP connection opened");
    taskManager.updateTask(emailTask, 40, "Sending messages");
}

int main(int argc, char* argv[]) {
    ServerConfig config;
    if (!parseArgs(argc, argv, config)) {
        return 1;
    }
    if (config.helpRequested) {
        return 0;
    }

    crow::SimpleApp app;
    TaskManager taskManager;

    if (config.seedDemoData) {
        seedDemoTasks(taskManager);
    }

    TaskRoutes taskRoutes(taskManager);
    taskRoutes.registerRoutes(app);

    std::cout << "Task Monitor API is running at http://" << config.host << ":" << config.port << "\n";
    app.bindaddr(config.host).port(config.port).multithreaded().run();

    return 0;
}
