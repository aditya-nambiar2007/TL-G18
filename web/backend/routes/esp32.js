import {Router} from "express";
import { login, entryLog, parkingLog, slotData, data } from "../controllers/esp32.js";
import { verify } from "../middlewares/esp32_verify.js";
import { sseHandler } from "../utils/sse.js";

const router = Router();

router.post("/login", login);
router.post("/entry-log", verify, entryLog);
router.post("/parking-log", verify, parkingLog);
router.post("/slot-data", verify, slotData);
router.get("/sse", (req, res) => sseHandler(req, res, data));

export default router;