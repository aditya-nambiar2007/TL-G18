# Smart Park Assist – Frontend

A single-file web dashboard for the Smart Park Assist IoT parking system. It shows each parking slot as a card in real time: **green = available**, **red = occupied**, **grey = no data yet**.

The frontend is one file (`smart-park-assist.html`) with no build step and no dependencies other than the Oswald Google Font.

---

## Features

- Login and signup screens (cookie/JWT session handled by the backend)
- Live slot updates over Server-Sent Events (SSE), with no page refresh
- Full current-state snapshot on load for Admin and Super-Admin users
- Slot count summary ("2 of 4 reported slots available")
- Shows the logged-in user's email and role, plus a Log out button
- Responsive layout (2×2 grid on desktop, single column on mobile) and automatic dark mode

---

## Setup

### 1. Place the file in the backend

Serve the frontend from the **same origin** as the backend. The session cookie is `httpOnly`, and the SSE endpoint sends `Access-Control-Allow-Origin: *`, which browsers reject for requests that include credentials.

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

### 2. Set the API base path

At the top of the `<script>` in the HTML file:

```js
const API = "/api";              // where the backend router is mounted
const DEFAULT_SLOTS = [1, 2, 3, 4];   // slots shown (grey) before any data arrives
```

Change `API` to match your `app.use("/…", router)` line. Add or remove ids in `DEFAULT_SLOTS` to match your lot. Any extra slot ids reported by the ESP32 are added automatically.

---

## Backend endpoints used

| Purpose | Method & path | Required role |
|---|---|---|
| Create account | `POST {API}/signup` | – |
| Log in | `POST {API}/login` | – |
| Current user (email, role) | `GET {API}/me` | User |
| Log out | `POST {API}/logout` | User |
| Current slot state | `GET {API}/parking-slots` | Admin |
| Live slot updates | `GET {API}/sse` | User |

### Data format

- **Snapshot** (`/parking-slots`): `{ "1": "Filled", "2": "Empty", ... }`
- **SSE event** `spot_update`: `{ "slotId": 3, "occupied": true, "timestamp": "..." }`

---

## How the UI behaves

- **Admin / Super-Admin:** the dashboard loads the current state of every slot, then keeps it updated through SSE.
- **User:** the backend only sends *changes*, so a slot stays grey ("Waiting for data") until its status changes or the ESP32 reports it.
- **Session expired:** if the SSE connection is rejected, the user is sent back to the login screen.
- **Slot data lives in server memory.** If the backend restarts, slots show as unknown until the ESP32s send their next update.

---

## Troubleshooting

| Problem | Likely cause |
|---|---|
| Login works but dashboard bounces back to login | JWT secret mismatch. Sign and verify with the same `JWT_SECRET` (some files fall back to `"supersecret"`, others to `"supersecretkey"`). Set `JWT_SECRET` in `.env`. |
| "Can't reach the server" | Wrong `API` path, or the page is not served from the backend's origin. |
| Status stays on "Reconnecting…" | SSE request is blocked: check cookies are sent (same origin) and the user has a valid session. |
| All slots grey for a normal user | Expected until an ESP32 posts a change. Log in as an Admin to see the full current state. |
| Slots never update | Check the ESP32 is posting to `/slot-data` or `/parking-log` with a valid token. |

---

## Customising

- **Colors:** edit the CSS variables at the top of the `<style>` block (`--free`, `--busy`, `--unknown`, `--bar`).
- **Title / labels:** edit the header text and the strings in `render()`.
- **More pages** (entry logs, parking history, user roles) can use the existing endpoints `/entry-logs`, `/parking-logs`, `/change-user-role` and `/esp32-credentials`.

---

## Project

Part of the TL-G18 Smart Park Assist project: ESP32 sensors → Node/Express + MongoDB backend → this web dashboard.
