#include "TaskManager.hpp"

TaskManager::TaskManager() {}

int TaskManager::createTask(std::string name, std::string message) {
    std::lock_guard<std::mutex> lock(mutex);

    int id = 0;
    while(tasks.size() != 0 && tasks.find(id) != tasks.end()) {
        id++;
    }

    Task task(id, name, TaskStatus::CREATED, 0, message);
    tasks[id] = task;

    //log
    events.push_back(TaskEvent::TaskEvent(task, TaskEventType::CREATED));

    return id;
}

bool TaskManager::startTask(int id, int progress, std::string message) {
    std::lock_guard<std::mutex> lock(mutex);

    if(tasks.find(id) == tasks.end() || tasks.find(id)->second.getStatus() != TaskStatus::CREATED) 
        return false;

    Task& task = tasks.find(id)->second;
    task.changeStatus(TaskStatus::RUNNING);
    task.addProgress(progress);
    if(message != "") task.changeMessage(message);

    //log
    events.push_back(TaskEvent::TaskEvent(task, TaskEventType::STARTED));

    return true;
}

bool TaskManager::updateTask(int id, int progress, std::string message) {
    std::lock_guard<std::mutex> lock(mutex);

    if(tasks.find(id) == tasks.end() || tasks.find(id)->second.getStatus() == TaskStatus::COMPLETED 
    || tasks.find(id)->second.getStatus() == TaskStatus::CREATED) 
        return false;

    Task& task = tasks.find(id)->second;
    TaskStatus status = task.getProgress() + progress >= 100 ?
     TaskStatus::COMPLETED : TaskStatus::RUNNING;
     
    task.addProgress(progress);
    task.changeStatus(status);
    if(message != "") task.changeMessage(message);

    //log
    if(task.getStatus() == TaskStatus::COMPLETED)
        events.push_back(TaskEvent::TaskEvent(task, TaskEventType::COMPLETED));
    else 
        events.push_back(TaskEvent::TaskEvent(task, TaskEventType::PROGRESSUPDATED));

    return true;
}

bool TaskManager::stopTask(int id, std::string message) {
    std::lock_guard<std::mutex> lock(mutex);

    auto tasksI = tasks.find(id);

    if(tasksI == tasks.end() || 
        tasksI->second.getStatus() == TaskStatus::COMPLETED ||
        tasksI->second.getStatus() == TaskStatus::CREATED) return false;

    Task& task = tasksI->second;
    task.changeStatus(TaskStatus::STOPPED);
    if(message != "") task.changeMessage(message);

    //log
    events.push_back(TaskEvent::TaskEvent(task, TaskEventType::STOPPED));

    return true;
}

bool TaskManager::errorTask(int id, std::string message) {
    std::lock_guard<std::mutex> lock(mutex);

    if(tasks.find(id) == tasks.end() || tasks.find(id)->second.getStatus() == TaskStatus::COMPLETED) return false;

    Task& task = tasks.find(id)->second;
    task.changeStatus(TaskStatus::FAILED);
    if(message != "") task.changeMessage(message);

    //log
    events.push_back(TaskEvent::TaskEvent(task, TaskEventType::FAILED));

    return true;
}

bool TaskManager::deleteTask(int id) {
    std::lock_guard<std::mutex> lock(mutex);

    if(tasks.find(id) == tasks.end() || tasks.find(id)->second.getStatus() == TaskStatus::RUNNING) return false;

    //log
    events.push_back(TaskEvent::TaskEvent(tasks.at(id), TaskEventType::DELETED));

    tasks.erase(id);

    return true;
}

bool TaskManager::changeMessage(int id, std::string message) {
    std::lock_guard<std::mutex> lock(mutex);

    if(tasks.find(id) == tasks.end() || tasks.find(id)->second.getStatus() == TaskStatus::COMPLETED) return false;

    Task& task = tasks.at(id);
    task.changeMessage(message);

    //log
    events.push_back(TaskEvent::TaskEvent(tasks.at(id), TaskEventType::MESSAGEUPDATED));

    return true;
}

bool TaskManager::simulation(int id, int numberSteps, int stepTime) {
    if(!getTask(id) || !(getTask(id)->getStatus() == TaskStatus::CREATED)) 
        return false;
    
    int i = 1;
    startTask(id, 0, "Start task");
    while(getTask(id)->getStatus() != TaskStatus::COMPLETED) {
        std::this_thread::sleep_for(std::chrono::seconds(stepTime));
        
        updateTask(id, 100/numberSteps, "update " + std::to_string(i++));
        printTask(id);
    }

    return true;
}

std::optional<Task> TaskManager::getTask(int id) {
    std::lock_guard<std::mutex> lock(mutex);

    auto it = tasks.find(id);
    if(it == tasks.end()) return std::nullopt;
    
    return it->second;
}

const std::vector<TaskEvent> TaskManager::getEvents() {
    std::lock_guard<std::mutex> lock(mutex);

    return events;
}

std::vector<Task> TaskManager::getAllTasks() {
    std::lock_guard<std::mutex> lock(mutex);

    std::vector<Task> allTasks;
    allTasks.reserve(tasks.size());

    for(auto& [_, task] : tasks) allTasks.push_back(task);
    return allTasks;
}

void TaskManager::printTask(int id) {
    auto i = getTask(id);
    if(i) std::cout << i->formatTask() << std::endl;
}

void TaskManager::printEvents() {
    for(auto i : getEvents()) {
        std::cout << i.toLogString() << std::endl;
    }
}

