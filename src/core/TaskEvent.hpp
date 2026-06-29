#pragma once

#include <iostream>
#include <string>
#include <chrono>
#include <sstream>

#include "core/Task.hpp"

enum class TaskEventType {
    CREATED = 0,
    STARTED = 1,
    PROGRESSUPDATED = 2,
    MESSAGEUPDATED = 3,
    COMPLETED = 4, 
    FAILED = 5,
    DELETED = 6,
    STOPPED = 7
};

class TaskEvent {
private:
    int taskId;
    std::string taskName;

    TaskStatus status;
    double progress;
    std::string message;

    TaskEventType type;
    std::chrono::system_clock::time_point time;

public:
    TaskEvent(int taskId, const std::string& taskName, 
        TaskStatus status, double progress, const std::string& message,
        TaskEventType type);
    TaskEvent(const Task& task, TaskEventType type);

    static std::string toString(TaskEventType type);

    int getId() const;
    std::string getName() const;

    TaskStatus getStatus() const;
    int getProgress() const;
    std::string getMessage() const;

    TaskEventType getType() const;
    std::chrono::system_clock::time_point getTimePoint() const; 

    static std::string timePointToString(const std::chrono::system_clock::time_point& tp);

    std::string toLogString();

};