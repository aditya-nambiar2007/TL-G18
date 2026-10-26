# Smart Park Assist – Frontend

A single-file web dashboard for the Smart Park Assist IoT parking system. It shows each parking slot as a card in real time: **green = available**, **red = occupied**, **grey = no data yet**.

The frontend is one file (`smart-park-assist.html`) with no build step and no dependencies other than the Oswald Google Font.

---

## Features

- Public read-only dashboard with live occupancy updates over Server-Sent Events (SSE)
- Responsive layout (2×2 grid on desktop, single column on mobile) and automatic dark mode

This frontend does not log users in. It reads parking occupancy from the public,
read-only `GET /api/esp32/sse` stream. ESP32 device authentication and protected
backend routes remain unchanged.

---

## Setup

### 1. Place the file in the backend

Serve the frontend from the **same origin** as the backend so the browser can
connect to the SSE endpoint without additional cross-origin configuration.

```
backend/
├── index.js
├── controllers/
├── middlewares/
├── routes/
├── utils/
└── public/
    └── index.html      <-- smart-park-assist.html, renamed
```

Then, in `index.js`:

```js
import express from "express";
app.use(express.static("public"));
```

Start the server (`npm run dev`) and open `http://<server-ip>:<port>/`.

### 2. Set the SSE endpoint

The dashboard connects to the ESP32 router's SSE endpoint. Update this setting
if the router is mounted at a different path:

```js
const API = "/api/esp32"; // where the ESP32 router is mounted
```

Add or remove ids in `DEFAULT_SLOTS` to match your lot. Any extra slot ids
reported by the ESP32 are added automatically.

---

## Backend endpoints used

The SSE stream is read-only and public so this dashboard can receive updates
without user login. ESP32 write routes continue to require device authentication.

| Purpose | Method & path | Required role |
|---|---|---|
| Live slot snapshot and updates | `GET /api/esp32/sse` | Public, read-only |
| ESP32 login | `POST /api/esp32/login` | Device credentials |
| ESP32 slot updates | `POST /api/esp32/slot-data` | Device token |
| ESP32 parking events | `POST /api/esp32/parking-log` | Device token |

Create ESP32 credentials through `POST /api/user/esp32-credentials` as a
Super-Admin. The returned `id` is the MongoDB document `_id`; use that value
with the generated `password` in the ESP32 login request. Previously issued
credentials with a separate generated ID must be re-created.

### Data format

- **SSE event** `slot_snapshot`: `{ "slots": { "1": "Filled", "2": "Empty", ... } }`
- **SSE event** `spot_update`: `{ "slotId": 3, "occupied": true, "timestamp": "..." }`

---

## How the UI behaves

- On connection, the SSE stream sends a `slot_snapshot` event with the latest
  in-memory slot states, followed by `spot_update` events as devices report changes.
- ESP32 device writes and other protected backend routes still require authentication.
- Slot data lives in server memory. If the backend restarts, slots are unknown
  until the ESP32s send their next update.

---

## Troubleshooting

| Problem | Likely cause |
|---|---|
| All slots are grey | The stream has not received slot data yet. Check the ESP32 is posting updates with a valid device token. |
| ESP32 data is not updating | Check the ESP32 is posting to `/slot-data` or `/parking-log` with valid device credentials. |

---

## Customising

- **Colors:** edit the CSS variables at the top of the `<style>` block (`--free`, `--busy`, `--unknown`, `--bar`).
- **Title / labels:** edit the header text and the strings in `render()`.
- **More pages** (entry logs, parking history, user roles) can use the existing
  authenticated user endpoints `/api/user/entry-logs`, `/api/user/parking-logs`,
  `/api/user/change-user-role` and `/api/user/esp32-credentials`.

---

## Project

Part of the TL-G18 Smart Park Assist project: ESP32 sensors → Node/Express + MongoDB backend → this web dashboard.
