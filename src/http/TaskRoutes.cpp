#include <http/TaskRoutes.hpp>

TaskRoutes::TaskRoutes(TaskManager& taskManager) 
    : taskManager(taskManager) 
{}

void TaskRoutes::registerRoutes(crow::SimpleApp& app) {
    //GET
    CROW_ROUTE(app, "/")([]() {
        return "Task manager is running";
    });
    CROW_ROUTE(app, "/health")([]() {
        return "Ok";
    });
    CROW_ROUTE(app, "/tasks")([this]() {
        return handleTasks();
    });
    CROW_ROUTE(app, "/tasks/<int>") ([this](int id) {
        return handleGetTaskById(id);
    });

    //POST
    CROW_ROUTE(app, "/tasks")
    .methods("POST"_method) 
    ([this](const crow::request& req) {
        return handleCreateTask(req);
    });

    CROW_ROUTE(app, "/tasks/<int>/start")
    .methods("POST"_method)
    ([this](const crow::request& req, int id) {
        return handleStartTask(req, id);
    });

    CROW_ROUTE(app, "/tasks/<int>/stop")
    .methods("POST"_method)
    ([this](const crow::request& req, int id) {
        return handleStopTask(req, id);
    });

    CROW_ROUTE(app, "/tasks/<int>/update")
    .methods("POST"_method)
    ([this](const crow::request &req, int id){ 
        return handleUpdateTask(req, id); 
    });

    CROW_ROUTE(app, "/tasks/<int>/error")
    .methods("POST"_method)
    ([this](const crow::request &req, int id){ 
        return handleErrorTask(req, id); 
    });

    //DELETE
    CROW_ROUTE(app, "/tasks/<int>")
    .methods("DELETE"_method)
    ([this](int id) {
        return handleDeleteTask(id);
    });

    //Additional routes
    CROW_ROUTE(app, "/tasks/<int>/message")
    .methods("POST"_method)
    ([this](const crow::request &req, int id) {
        return handleMessage(req, id);
    });
    CROW_ROUTE(app, "/events")([this]() {
        return handleEvents();
    });
}

// All tasks
crow::response TaskRoutes::handleTasks() {
    std::vector<Task> tasks = taskManager.getAllTasks();

    crow::json::wvalue json;
    
    json["count"] = tasks.size();
    for(int i = 0; i < tasks.size(); i++) {
        json["tasks"][i] = taskToJson(tasks[i]);
    }

    return jsonResponse(200, json);
}

// Task by id
crow::response TaskRoutes::handleGetTaskById(int id) {
    auto task = taskManager.getTask(id);
    if(!task) return errorResponse(404, "Task not found");

    crow::json::wvalue json = taskToJson(*task);

    return jsonResponse(200, json);
}

// Create task
crow::response TaskRoutes::handleCreateTask(const crow::request& req) {
    auto data = crow::json::load(req.body);
    if(!data) return errorResponse(400, "Invalid JSON");

    if(!data.has("name")) {
        return errorResponse(400, "Field 'name' is required");
    }

    std::string name = data["name"].s();
    if(name.empty()) return errorResponse(400, "Task name is empty");
    
    std::string message = "";
    if(data.has("message")) {
        message = data["message"].s();
    }

    int id = taskManager.createTask(name, message);
    auto task = taskManager.getTask(id);

    if(!task) return errorResponse(500, "Internal server error");
    
    crow::json::wvalue json = taskToJson(*task);

    return jsonResponse(201, json);
}

// Start task
crow::response TaskRoutes::handleStartTask(const crow::request& req, int id) {
    if(!taskManager.getTask(id)) {
        return errorResponse(404, "Task not found");
    }

    auto data = crow::json::load(req.body);
    if(!data) return errorResponse(400, "Invalid JSON");

    if(!data.has("progress") || data["progress"].t() != crow::json::type::Number) {
        return errorResponse(400, "Field 'progress' must be a number");
    }

    int progress = data["progress"].i();
    if(progress < 0) return errorResponse(400, "Progress cannot be negative");

    std::string message = "";
    if(data.has("message")) message = data["message"].s();

    if(!taskManager.startTask(id, progress, message)) {
        return errorResponse(409, "Task cannot be started");
    }

    crow::json::wvalue json = taskToJson(*taskManager.getTask(id));

    return jsonResponse(200, json);
}

// Stop task
crow::response TaskRoutes::handleStopTask(const crow::request& req, int id) {
    if(!taskManager.getTask(id)) {
        return errorResponse(404, "Task not found");
    }
    
    auto data = crow::json::load(req.body);
    if(!data) return errorResponse(400, "Invalid JSON");

    std::string message = "";
    if(data.has("message")) message = data["message"].s();

    if(!taskManager.stopTask(id, message)) {
        return errorResponse(409, "Task cannot be stopped");
    }

    crow::json::wvalue json = taskToJson(*taskManager.getTask(id));

    return jsonResponse(200, json);
}

// Update task
crow::response TaskRoutes::handleUpdateTask(const crow::request& req, int id) {
    if(!taskManager.getTask(id)) {
        return errorResponse(404, "Task not found");
    }

    auto data = crow::json::load(req.body);
    if(!data) return errorResponse(400, "Invalid JSON");

    if(!data.has("progress") || data["progress"].t() != crow::json::type::Number) {
        return errorResponse(400, "Field 'progress' must be a number");
    }

    int progress = data["progress"].i();
    if(progress < 0) return errorResponse(400, "Progress cannot be negative");

    std::string message = "";
    if(data.has("message")) message = data["message"].s();

    if(!taskManager.updateTask(id, progress, message)) {
        return errorResponse(409, "Task cannot be updated");
    }

    crow::json::wvalue json = taskToJson(*taskManager.getTask(id));

    return jsonResponse(200, json);
}

// Error task
crow::response TaskRoutes::handleErrorTask(const crow::request& req, int id) {
    if(!taskManager.getTask(id)) {
        return errorResponse(404, "Task not found");
    }

    auto data = crow::json::load(req.body);
    if(!data) return errorResponse(400, "Invalid JSON");

    std::string message = "";
    if(data.has("message")) message = data["message"].s();

    if(!taskManager.errorTask(id, message)) {
        return errorResponse(409, "Task cannot be failed");
    }

    crow::json::wvalue json = taskToJson(*taskManager.getTask(id));

    return jsonResponse(200, json);
}

// Delete task
crow::response TaskRoutes::handleDeleteTask(int id) {
    if(!taskManager.getTask(id)) {
        return errorResponse(404, "Task not found");
    }

    if(!taskManager.deleteTask(id)) {
        return errorResponse(409, "Task cannot be deleted");
    }
    return messageResponse(200, "Task deleted");
}

// Change task message
crow::response TaskRoutes::handleMessage(const crow::request& req, int id) {
    if(!taskManager.getTask(id)) {
        return errorResponse(404, "Task not found");
    }

    auto data = crow::json::load(req.body);
    if(!data) return errorResponse(400, "Invalid JSON");

    if(!data.has("message")) {
        return errorResponse(400, "Field 'message' is required");
    }

    std::string message = data["message"].s();
    if(message.empty()) return errorResponse(400, "Task message is empty");

    if(!taskManager.changeMessage(id, message)) {
        return errorResponse(409, "Message cannot be changed");
    }

    crow::json::wvalue json = taskToJson(*taskManager.getTask(id));

    return jsonResponse(200, json);
}

// All task manager events
crow::response TaskRoutes::handleEvents() {
    const std::vector<TaskEvent> events = taskManager.getEvents();

    crow::json::wvalue json;

    json["count"] = events.size();
    for(size_t i = 0; i < events.size(); i++) {
        json["events"][i] = eventToJson(events[i]);
    }

    return jsonResponse(200, json);
}

// Task to json
crow::json::wvalue TaskRoutes::taskToJson(const Task& task) {
    crow::json::wvalue wv;
    wv["id"] = task.getId();
    wv["name"] = task.getName();
    wv["progress"] = task.getProgress();
    wv["status"] = Task::toString(task.getStatus());
    wv["message"] = task.getMessage();
    return wv;
}

// Event to json
crow::json::wvalue TaskRoutes::eventToJson(const TaskEvent& event) {
    crow::json::wvalue wv;
    wv["id"] = event.getId();
    wv["name"] = event.getName();
    wv["progress"] = event.getProgress();
    wv["status"] = Task::toString(event.getStatus());
    wv["message"] = event.getMessage();
    wv["type"] = TaskEvent::toString(event.getType()); 
    wv["timestamp"] = TaskEvent::timePointToString(event.getTimePoint());
    return wv;
}

// Message response
crow::response TaskRoutes::messageResponse(int code, const std::string& message) {
    crow::json::wvalue json;
    json["message"] = message;
    return jsonResponse(code, json);
}

// Error response
crow::response TaskRoutes::errorResponse(int code, const std::string& message) {
    crow::json::wvalue json;
    json["error"] = message;
    return jsonResponse(code, json);
}

// Json response
crow::response TaskRoutes::jsonResponse(int code, const crow::json::wvalue& body) {
    crow::response res;
    res.code = code;
    res.set_header("Content-Type", "application/json");
    res.write(body.dump());
    return res;
}