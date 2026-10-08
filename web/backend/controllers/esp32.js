import { Esp32LogIn, EntryLog, ParkingLog } from "../db/db.js";
import jwt from "jsonwebtoken";
import { hashPassword, comparePassword } from "../utils/password.js";
import { notifyParkingSlotChange } from "../utils/sse.js";

let slots = {};

const login = async (req, res) => {
    const { id, password } = req.body || {};
    if (!id || !password) return res.status(400).json({ ok: false, error: "Missing id or password" });

    const device = await Esp32LogIn.findById(id);
    if (!device) return res.status(401).json({ ok: false, error: "Device not found" });

    if (!comparePassword(password, device.password, device.salt)) {
        return res.status(401).json({ ok: false, error: "Invalid password" });
    }

    const token = jwt.sign({ id: device._id }, process.env.JWT_SECRET || "supersecret", { expiresIn: '2d' });
    res.cookie("token", token, { httpOnly: true, secure: process.env.NODE_ENV === "production" });

    // Shortened JSON response with token payload for microcontroller HTTP clients
    return res.status(200).json({ ok: true, token });
};

const entryLog = async (req, res) => {
    const { task, slotsAvailable } = req.body || {};
    if (!task) return res.status(400).json({ ok: false, error: "Missing required fields" });

    if (task === "Exit") {
        const newEntryLog = new EntryLog({ task });
        await newEntryLog.save();
        return res.status(201).json({ ok: true });
    } else {
        const newEntryLog = new EntryLog({ task, slotsAvailable });
        await newEntryLog.save();
        return res.status(201).json({ ok: true });
    }
};

const parkingLog = async (req, res) => {
    const { parkingSlotId, task } = req.body || {};
    if (!parkingSlotId || !task) return res.status(400).json({ ok: false, error: "Missing required fields" });

    const newParkingLog = new ParkingLog({ parkingSlotId, task: task == 1 ? "Entry" : "Exit" });
    await newParkingLog.save();

    const status = task == 1 ? "Filled" : "Empty";
    if (slots[parkingSlotId] !== status) {
        slots[parkingSlotId] = status;
        notifyParkingSlotChange(parkingSlotId, status);
    }

    return res.status(201).json({ ok: true });
};

const slotData = async (req, res) => {
    const { data } = req.body || {};
    for (const parkingSlotId in data) {
        if (!Object.hasOwn(data, parkingSlotId)) continue;
        const status = data[parkingSlotId] == 1 ? "Filled" : "Empty";
        if (slots[parkingSlotId] !== status) {
            slots[parkingSlotId] = status;
            notifyParkingSlotChange(parkingSlotId, status);
        }
    }

    return res.status(200).json({ ok: true });
};

const data = () => slots;

export { login, entryLog, parkingLog, slotData, data };