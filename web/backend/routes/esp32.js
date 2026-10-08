import {Router} from "express";
import { login, entryLog, parkingLog, slotData } from "../controllers/esp32.js";
import { verify } from "../middlewares/esp32_verify.js";

const router = Router();

router.post("/login", login);
router.post("/entry-log", verify, entryLog);
router.post("/parking-log", verify, parkingLog);
router.post("/slot-data", verify, slotData);

export default router;