import { Esp32LogIn, EntryLog, ParkingLog } from "../db/db.js";
import mongoose from "../db/db.js";
import jwt from "jsonwebtoken";
import { hashPassword, comparePassword } from "../utils/password.js";
import { notifyParkingSlotChange } from "../utils/sse.js";

let slots = {};

// POST /api/esp32/login
const login = async (req, res) => {
    try {
        const { id, password } = req.body || {};
        if (!id || !password) {
            return res.status(400).json({ ok: false, error: "Missing id or password" }); // 400 Bad Request
        }

        if (!mongoose.isValidObjectId(id)) {
            return res.status(401).json({ ok: false, error: "Device not found" }); // 401 Unauthorized
        }

        const device = await Esp32LogIn.findById(id);
        if (!device) {
            return res.status(401).json({ ok: false, error: "Device not found" }); // 401 Unauthorized
        }

        if (!comparePassword(password, device.password, device.salt)) {
            return res.status(401).json({ ok: false, error: "Invalid password" }); // 401 Unauthorized
        }

        const token = jwt.sign({ id: device._id }, process.env.JWT_SECRET || "supersecret", { expiresIn: '2d' });
        res.cookie("token", token, { httpOnly: true, secure: process.env.NODE_ENV === "production" });

        return res.status(200).json({ ok: true, token }); // 200 OK
    } catch (error) {
        console.error("Error in ESP32 login:", error);
        return res.status(500).json({ ok: false, error: "Internal server error" }); // 500 Internal Server Error
    }
};

// POST /api/esp32/entry-log
const entryLog = async (req, res) => {
    try {
        const { task, slotsAvailable } = req.body || {};
        if (!task || (task !== "Entry" && task !== "Exit")) {
            return res.status(400).json({ ok: false, error: "Missing or invalid 'task' field. Must be 'Entry' or 'Exit'." }); // 400 Bad Request
        }

        if (task === "Entry" && typeof slotsAvailable === "number" && slotsAvailable < 0) {
            return res.status(409).json({ ok: false, error: "Parking lot is full" }); // 409 Conflict
        }

        if (task === "Exit") {
            const newEntryLog = new EntryLog({ task });
            await newEntryLog.save();
            return res.status(201).json({ ok: true }); // 201 Created
        } else {
            const newEntryLog = new EntryLog({ task, slotsAvailable });
            await newEntryLog.save();
            return res.status(201).json({ ok: true }); // 201 Created
        }
    } catch (error) {
        console.error("Error in entryLog:", error);
        return res.status(500).json({ ok: false, error: "Internal server error" }); // 500 Internal Server Error
    }
};

// POST /api/esp32/parking-log
const parkingLog = async (req, res) => {
    try {
        const { parkingSlotId, task } = req.body || {};
        if (parkingSlotId === undefined || task === undefined) {
            return res.status(400).json({ ok: false, error: "Missing required fields: parkingSlotId or task" }); // 400 Bad Request
        }

        const newParkingLog = new ParkingLog({ parkingSlotId, task: task == 1 ? "Entry" : "Exit" });
        await newParkingLog.save();

        const status = task == 1 ? "Filled" : "Empty";
        if (slots[parkingSlotId] !== status) {
            slots[parkingSlotId] = status;
            notifyParkingSlotChange(parkingSlotId, status);
        }

        return res.status(201).json({ ok: true }); // 201 Created
    } catch (error) {
        console.error("Error in parkingLog:", error);
        return res.status(500).json({ ok: false, error: "Internal server error" }); // 500 Internal Server Error
    }
};

// POST /api/esp32/slot-data
const slotData = async (req, res) => {
    try {
        const { data } = req.body || {};
        if (!data || typeof data !== "object") {
            return res.status(400).json({ ok: false, error: "Missing or invalid 'data' payload object" }); // 400 Bad Request
        }

        for (const parkingSlotId in data) {
            if (!Object.hasOwn(data, parkingSlotId)) continue;
            const status = data[parkingSlotId] == 1 ? "Filled" : "Empty";
            if (slots[parkingSlotId] !== status) {
                slots[parkingSlotId] = status;
                notifyParkingSlotChange(parkingSlotId, status);
            }
        }

        return res.status(200).json({ ok: true }); // 200 OK
    } catch (error) {
        console.error("Error in slotData:", error);
        return res.status(500).json({ ok: false, error: "Internal server error" }); // 500 Internal Server Error
    }
};

const data = () => slots;

export { login, entryLog, parkingLog, slotData, data };