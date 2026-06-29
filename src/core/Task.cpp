#include "Task.hpp"

Task::Task() {}

Task::Task(int id, std::string name, TaskStatus status, double progress, std::string message) 
: id(id), name(name), status(status), progress(progress), message(message) {}

bool Task::changeStatus(TaskStatus newStatus) {
    if(newStatus == TaskStatus::CREATED) {
        return false;
    }
    else if(newStatus == TaskStatus::RUNNING) {
        if(status == TaskStatus::COMPLETED) return false;
    }
    else if(newStatus == TaskStatus::STOPPED) {
        if(status == TaskStatus::COMPLETED || status == TaskStatus::CREATED) 
            return false;
    }
    else if(newStatus == TaskStatus::COMPLETED) {
        //if(status == TaskStatus::STOPPED) return false;
    }
    else if(newStatus == TaskStatus::FAILED) {
        if(status == TaskStatus::COMPLETED) return false;
    }

    status = newStatus;
    return true;
}

void Task::statusCheck() {
    if(status == TaskStatus::FAILED) {
        std::cout << "Error" << std::endl;
    }
    else if(progress >= 1) {
        changeStatus(TaskStatus::COMPLETED);
    }
    else if(status == TaskStatus::CREATED || status == TaskStatus::STOPPED) {
        changeStatus(TaskStatus::RUNNING);
    }
}

void Task::addProgress(int newProgress) {
    if(status != TaskStatus::FAILED && status != TaskStatus::COMPLETED) {
        double newProg = static_cast<double>(newProgress)/100;

        progress = progress + newProg >= 1 ? 1 : progress + newProg;
    }
}

void Task::changeMessage(std::string newMessage) {
    message = newMessage;
}

int Task::getId() const {
    return this->id;
}
std::string Task::getName() const{
    return this->name;
}
TaskStatus Task::getStatus() const {
    return this->status;
}
int Task::getProgress() const {
    return this->progress*100;
}
std::string Task::getMessage() const {
    return this->message;
}

std::string Task::toString(TaskStatus status) {
        switch (status)
        {
            case TaskStatus::CREATED: return "Created";
            case TaskStatus::RUNNING: return "Running";
            case TaskStatus::STOPPED: return "Stopped";
            case TaskStatus::COMPLETED: return "Completed";
            case TaskStatus::FAILED: return "Failed";
        }
        return "Unknown";
}

std::string Task::formatTask() {
        std::ostringstream oss;
        oss << progress*100;

        std::string str = std::to_string(id) + ", " 
        + name + ", " + toString(status) + ", " 
        + oss.str() + "%, " + message;
        return str;
    }
