#pragma once

#include <chrono>
#include <mutex>
#include <optional>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

#include "core/Task.hpp"
#include "core/TaskEvent.hpp"

class TaskManager {
private:
    mutable std::mutex mutex;
    std::unordered_map<int, Task> tasks;
    std::vector<TaskEvent> events;

public:
    TaskManager();

    int createTask(std::string name, std::string message);

    bool startTask(int id, int progress, std::string message);
    bool updateTask(int id, int progress, std::string message);
    bool stopTask(int id, std::string message);
    bool errorTask(int id, std::string message);
    bool deleteTask(int id);
    bool changeMessage(int id, std::string message);

    bool simulation(int id, int numberSteps, int stepTime);

    std::optional<Task> getTask(int id);
    const std::vector<TaskEvent> getEvents();
    std::vector<Task> getAllTasks();

    void printTask(int id);
    void printEvents();
};
