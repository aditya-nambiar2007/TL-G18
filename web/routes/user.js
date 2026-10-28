import { Router } from "express";
//User routes
import {
    signup,
    login,
    getUserInfo,
    logout,
    sseHandler
} from "../controllers/user.js";
//Admin routes
import {
    getEntryLogs,
    getParkingLogs,
    getCurrentParkingSlots
} from "../controllers/admin.js";
//Super Admin routes
import { createESP32Credentials, getUsers, updateRole } from "../controllers/super_admin.js";

import { check_role } from "../middlewares/check_role.js";

const router = Router();

router.post("/signup", signup);
router.post("/login", login);
router.get("/me", check_role("User"), getUserInfo);
router.post("/logout", check_role("User"), logout);
router.get("/entry-logs", check_role("Admin"), getEntryLogs);
router.get("/parking-logs", check_role("Admin"), getParkingLogs);
router.get("/parking-slots", check_role("Admin"), getCurrentParkingSlots);
router.get("/super-admin/users", check_role("Super-Admin"), getUsers);
router.post("/esp32-credentials", check_role("Super-Admin"), createESP32Credentials);
router.post("/change-user-role", check_role("Super-Admin"), updateRole);
router.get("/sse", check_role("User"), sseHandler);

export default router;