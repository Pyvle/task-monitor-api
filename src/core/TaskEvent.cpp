#include "core/TaskEvent.hpp"

#include <iomanip>

TaskEvent::TaskEvent(
    int taskId, 
    const std::string& taskName, 
    TaskStatus status, 
    double progress, 
    const std::string& message,
    TaskEventType type
) : 
    taskId(taskId), 
    taskName(taskName),
    status(status), 
    progress(progress), 
    message(message),
    type(type), 
    time(std::chrono::system_clock::now()) 
{}

TaskEvent::TaskEvent(const Task& task, TaskEventType type) : 
    taskId(task.getId()), 
    taskName(task.getName()),
    status(task.getStatus()), 
    progress(task.getProgress()), 
    message(task.getMessage()),
    type(type), 
    time(std::chrono::system_clock::now())  
{}

std::string TaskEvent::toString(TaskEventType type) {
    switch (type)
        {
            case TaskEventType::CREATED: return "Created";
            case TaskEventType::STARTED: return "Started";
            case TaskEventType::PROGRESSUPDATED: return "Progress updated";
            case TaskEventType::MESSAGEUPDATED: return "Message updated";
            case TaskEventType::COMPLETED: return "Completed";
            case TaskEventType::FAILED: return "Failed";
            case TaskEventType::DELETED: return "Deleted";
            case TaskEventType::STOPPED: return "Stopped";
        }
        return "Unknown";
}

int TaskEvent::getId() const {
    return this->taskId;
}
std::string TaskEvent::getName() const{
    return this->taskName;
}
TaskStatus TaskEvent::getStatus() const {
    return this->status;
}
int TaskEvent::getProgress() const {
    return this->progress;
}
std::string TaskEvent::getMessage() const {
    return this->message;
}

TaskEventType TaskEvent::getType() const {
    return this->type;
}
std::chrono::system_clock::time_point TaskEvent::getTimePoint() const {
    return this->time;
}


std::string TaskEvent::timePointToString(const std::chrono::system_clock::time_point& tp) {
    std::time_t time = std::chrono::system_clock::to_time_t(tp);

    std::tm localTime{};
    #ifdef _WIN32
        localtime_s(&localTime, &time);
    #else
        localtime_r(&localTime, &time);
    #endif

    std::ostringstream oss;
    oss << std::put_time(&localTime, "%H:%M:%S");
    return oss.str();
}

std::string TaskEvent::toLogString() {
    std::ostringstream oss;
    oss << progress;

    return "[" + timePointToString(time) + "] Task " + std::to_string(taskId) + " \"" + taskName +
    "\" " + Task::toString(status) + " " + oss.str() + "% \"" + message + 
    "\" (" + toString(type) + ")";
}


