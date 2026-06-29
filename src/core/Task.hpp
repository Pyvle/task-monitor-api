#pragma once

#include <iostream>
#include <sstream>
#include <string>

enum class TaskStatus {
    CREATED = 0,
    RUNNING = 1,
    STOPPED = 2,
    COMPLETED = 3,
    FAILED = 4
};

class Task {
private:
    int id;
    std::string name;
    TaskStatus status;
    double progress;
    std::string message;

public:
    Task();

    Task(int id, std::string name, TaskStatus status, double progress, std::string message);

    bool changeStatus(TaskStatus status);

    void statusCheck();

    void addProgress(int newProgress);

    void changeMessage(std::string newMessage);

    int getId() const;
    std::string getName() const;
    TaskStatus getStatus() const;
    int getProgress() const;
    std::string getMessage() const;

    static std::string toString(TaskStatus status);

    std::string formatTask();
};