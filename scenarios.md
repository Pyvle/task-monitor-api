# API Scenarios

## Task Status Rules

- `Created` can move to:
  - `Running`
  - `Failed`
- `Running` can move to:
  - `Stopped`
  - `Completed`
  - `Failed`
- `Stopped` can move to:
  - `Running`
  - `Failed`
- `Completed` is a final successful state.
- `Failed` can be deleted or inspected through events.

## Create Task

### Valid request

Request:

```http
POST /tasks
Content-Type: application/json

{
  "name": "Import report",
  "message": "Waiting for file"
}
```

Expected result:

- Status code: `201`
- Response contains task JSON
- `status` is `Created`
- `progress` is `0`
- `Created` event is added

### Missing message

Request:

```http
POST /tasks
Content-Type: application/json

{
  "name": "Import report"
}
```

Expected result:

- Status code: `201`
- `message` is an empty string

### Missing name

Request:

```http
POST /tasks
Content-Type: application/json

{
  "message": "Waiting for file"
}
```

Expected result:

- Status code: `400`
- Response contains `Field 'name' is required`

### Empty name

Request:

```http
POST /tasks
Content-Type: application/json

{
  "name": "",
  "message": "Waiting for file"
}
```

Expected result:

- Status code: `400`
- Response contains `Task name is empty`

### Invalid JSON

Request:

```http
POST /tasks
Content-Type: application/json

{ invalid json
```

Expected result:

- Status code: `400`
- Response contains `Invalid JSON`

## Update Task Progress

1. Create a task.
2. Start it with `POST /tasks/{id}/start`.
3. Update it with `POST /tasks/{id}/update`.
4. Check that progress grows and lifecycle events are added.
5. When progress reaches `100`, status becomes `Completed`.

## Error Handling

- Unknown task id returns `404`.
- Invalid JSON returns `400`.
- Invalid state transition returns `409`.
- Negative progress returns `400`.
