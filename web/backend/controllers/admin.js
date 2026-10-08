import { EntryLog, ParkingLog } from "../db/db.js";
import { data } from "./esp32.js";

const getEntryLogs = async (req, res) => {
    const fromDate = req.query.from ? new Date(req.query.from) : new Date(0);
    const toDate = req.query.to ? new Date(req.query.to) : new Date();

    const logs = await EntryLog.find({
        time: {
            $gte: fromDate,
            $lte: toDate
        }
    }).sort({ createdAt: -1 });

    res.json(logs);
}

const getParkingLogs = async (req, res) => {
    const parkingSlotId = req.query.parkingSlotId;
    const fromDate = req.query.from ? new Date(req.query.from) : new Date(0);
    const toDate = req.query.to ? new Date(req.query.to) : new Date();
    const parkingslots = await ParkingLog.find({
        parkingSlotId,
        time: {
            $gte: fromDate,
            $lte: toDate
        }
    }).sort({ createdAt: -1 });
    res.json(parkingslots);
}

const getCurrentParkingSlots = (req, res) => res.json(data());

export { getEntryLogs, getParkingLogs, getCurrentParkingSlots };