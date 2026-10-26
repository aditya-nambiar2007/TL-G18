import jwt from "jsonwebtoken";
import { Esp32LogIn } from "../db/db.js";

export const verify = async (req, res, next) => {
    let token = req.cookies?.token;

    // Support standard HTTP Authorization header used by ESP32 (Authorization: Bearer <token>)
    if (!token && req.headers.authorization && req.headers.authorization.startsWith("Bearer ")) {
        token = req.headers.authorization.substring(7);
    }

    if (!token) return res.status(401).json({ ok: false, error: "Unauthorized: no token provided" });

    try {
        const decoded = jwt.verify(token, process.env.JWT_SECRET || "supersecretkey");

        if (!decoded || !decoded.id) return res.status(401).json({ ok: false, error: "Unauthorized: invalid token payload" });

        const esp32 = await Esp32LogIn.findById(decoded.id);

        if (!esp32) return res.status(401).json({ ok: false, error: "Unauthorized: device not found" });

        req.esp32 = esp32;
        return next();
    } catch (error) {
        return res.status(401).json({ ok: false, error: "Unauthorized: invalid token" });
    }
};

export default verify;