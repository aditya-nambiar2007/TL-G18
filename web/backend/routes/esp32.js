import { Router } from "express";
import { login, entryLog, parkingLog, slotData, data } from "../controllers/esp32.js";
import { verify } from "../middlewares/esp32_verify.js";
import { sseHandler } from "../utils/sse.js";

const router = Router();

const loggingMiddleware = (req, res, next) => {
    if (req.method !== "POST") return next();

    const body = req.body && typeof req.body === "object" ? req.body : {};
    const safeBody = Object.fromEntries(
        Object.entries(body).map(([key, value]) => [
            key,
            /password|token|secret/i.test(key) ? "[REDACTED]" : value
        ])
    );

    console.log(`${req.method} ${req.path}`);
    console.table(safeBody);
    return next();
};

router.use(loggingMiddleware);

router.post("/login", login);
router.post("/entry-log", verify, entryLog);
router.post("/parking-log", verify, parkingLog);
router.post("/slot-data", verify, slotData);
router.get("/sse", (req, res) => sseHandler(req, res, data));

export default router;
