# task-monitor-api

C++ REST API service for tracking task execution progress and lifecycle events.

The project demonstrates a small backend service built with C++20, Crow, JSON
request handling, HTTP routing, task state transitions, event logging, and
thread-safe in-memory storage.

## Features

- Create and track long-running tasks
- Start, stop, update, fail, and delete tasks
- Validate JSON request bodies
- Return consistent JSON responses
- Keep lifecycle events for audit/debugging
- Run as a small HTTP API service

## Tech Stack

- C++20
- Crow
- CMake
- vcpkg

## API

| Method | Endpoint | Description |
| --- | --- | --- |
| `GET` | `/health` | Health check |
| `GET` | `/tasks` | List all tasks |
| `GET` | `/tasks/{id}` | Get one task |
| `POST` | `/tasks` | Create task |
| `POST` | `/tasks/{id}/start` | Start task |
| `POST` | `/tasks/{id}/update` | Update task progress |
| `POST` | `/tasks/{id}/stop` | Stop task |
| `POST` | `/tasks/{id}/error` | Mark task as failed |
| `POST` | `/tasks/{id}/message` | Update task message |
| `DELETE` | `/tasks/{id}` | Delete task |
| `GET` | `/events` | List task lifecycle events |

## Build

Install vcpkg and set `VCPKG_ROOT`:

```powershell
$env:VCPKG_ROOT = "C:\path\to\vcpkg"
```

Configure and build:

```powershell
cmake --preset default
cmake --build build --config Debug
```

You can also pass the vcpkg toolchain directly:

```powershell
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=C:\path\to\vcpkg\scripts\buildsystems\vcpkg.cmake
cmake --build build --config Debug
```

## Run

```powershell
.\build\Debug\task-monitor.exe
```

Optional arguments:

```powershell
.\build\Debug\task-monitor.exe --host 127.0.0.1 --port 8080
.\build\Debug\task-monitor.exe --seed-demo
```

## Request Examples

Create a task:

```powershell
curl -X POST http://127.0.0.1:8080/tasks `
  -H "Content-Type: application/json" `
  -d "{\"name\":\"Import report\",\"message\":\"Waiting for file\"}"
```

Start a task:

```powershell
curl -X POST http://127.0.0.1:8080/tasks/0/start `
  -H "Content-Type: application/json" `
  -d "{\"progress\":10,\"message\":\"Started\"}"
```

Update progress:

```powershell
curl -X POST http://127.0.0.1:8080/tasks/0/update `
  -H "Content-Type: application/json" `
  -d "{\"progress\":40,\"message\":\"Processing\"}"
```

List events:

```powershell
curl http://127.0.0.1:8080/events
```

## Notes

Storage is currently in-memory by design. The first portfolio version focuses on
API behavior, state transitions, validation, and event tracking without adding a
database layer.

## Roadmap

- Add automated tests for state transitions
- Add request/response examples as a Postman collection
- Add OpenAPI documentation
- Add optional SQLite or PostgreSQL persistence
- Add Docker-based local run configuration
