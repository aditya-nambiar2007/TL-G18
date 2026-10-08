import { Esp32LogIn, EntryLog, ParkingLog } from "../db/db.js"
import jwt from "jsonwebtoken";
import { hashPassword, comparePassword } from "../utils/password.js";
import { notifyParkingSlotChange } from "../utils/sse.js";

let slots = {

}

const login = async (req, res) => {
    const device = await Esp32LogIn.findById(req.body.id);
    if (!device) return res.status(401).json({ message: "Unauthorized: device not found" });
    if (!comparePassword(req.body.password, device.password, device.salt)) return res.status(401).json({ message: "Unauthorized: invalid password" });
    const token = jwt.sign({ id: device._id }, process.env.JWT_SECRET || "supersecret", { expiresIn: '2d' });
    res.cookie("token", token, { httpOnly: true, secure: process.env.NODE_ENV === "production" });
    res.status(200).json({ message: "Login successful" });
}

const entryLog = async (req, res) => {
    const { task, slotsAvailable } = req.body;
    if (!task) return res.status(400).json({ message: "Bad Request: missing required fields" });
    if (task === "Exit") {
        const newEntryLog = new EntryLog({ task });
        await newEntryLog.save();
        return res.status(201).json({ message: "Entry log created successfully" });
    }
    else {
        const newEntryLog = new EntryLog({ task, slotsAvailable });
        await newEntryLog.save();
        return res.status(201).json({ message: "Entry log created successfully" });
    }
}

const parkingLog = async (req, res) => {
    const { parkingSlotId, task } = req.body;
    if (!parkingSlotId || !task) return res.status(400).json({ message: "Bad Request: missing required fields" });
    const newParkingLog = new ParkingLog({ parkingSlotId, task: task == 1 ? "Entry" : "Exit" });
    await newParkingLog.save();
    const status = task == 1 ? "Filled" : "Empty";
    if (slots[parkingSlotId] !== status) {
        slots[parkingSlotId] = status;
        notifyParkingSlotChange(parkingSlotId, status);
    }
    return res.status(201).json({ message: "Parking log created successfully" });
}

const slotData = async (req, res) => {
    const { data } = req.body;
    for (const parkingSlotId in data) {
        if (!Object.hasOwn(data, parkingSlotId)) continue;
        const status = data[parkingSlotId] == 1 ? "Filled" : "Empty";
        if (slots[parkingSlotId] !== status) {
            slots[parkingSlotId] = status;
            notifyParkingSlotChange(parkingSlotId, status);
        }
    }
    return res.status(200).json({ message: "Parking slots updated successfully" });
}

const data = () => slots

export { login, entryLog, parkingLog, slotData, data }; 