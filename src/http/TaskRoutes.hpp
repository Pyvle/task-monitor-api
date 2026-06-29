#pragma once

#include <iostream>
#include <crow.h>
#include <string>
#include <vector>

#include "core/TaskManager.hpp"

class TaskRoutes {
public:
    explicit TaskRoutes(TaskManager& taskManager);
    void registerRoutes(crow::SimpleApp& app);

    //GET
    crow::response handleTasks();
    crow::response handleGetTaskById(int id);
    //POST
    crow::response handleCreateTask(const crow::request& req);
    crow::response handleStartTask(const crow::request& req, int id);
    crow::response handleStopTask(const crow::request& req, int id);
    crow::response handleUpdateTask(const crow::request& req, int id);
    crow::response handleErrorTask(const crow::request& req, int id);
    //DELETE
    crow::response handleDeleteTask(int id);

    //Additional routes
    crow::response handleMessage(const crow::request& req, int id);
    crow::response handleEvents();

    //Auxiliary functions
    crow::json::wvalue taskToJson(const Task& task);
    crow::json::wvalue eventToJson(const TaskEvent& event);

    // Response
    crow::response messageResponse(int code, const std::string& message);
    crow::response errorResponse(int code, const std::string& message);
    crow::response jsonResponse(int code, const crow::json::wvalue& body);

private:
    TaskManager& taskManager;
};