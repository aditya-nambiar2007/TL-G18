import mongoose, { Esp32LogIn } from "../db/db.js";
import { hashPassword, newESP32 } from "../utils/password.js";
import { User } from "../db/db.js";
import { isConfiguredAdmin } from "../utils/roles.js";

const createESP32Credentials = async (req, res) => {
    try {
        const { password, salt } = newESP32();
        const device = await new Esp32LogIn({
            password: hashPassword(password, salt),
            salt
        }).save();
        res.status(201).json({ id: device._id, password });
    } catch (error) {
        console.error("Error creating ESP32 credentials:", error);
        res.status(500).json({ message: "Could not create ESP32 credentials" });
    }
};

const getUsers = async (_req, res) => {
    try {
        const users = await User.find({}, "email role").sort({ email: 1 }).lean();
        res.json(users.map(user => ({
            id: user._id,
            email: user.email,
            role: isConfiguredAdmin(user.email) ? "Super-Admin" : user.role,
            roleLocked: isConfiguredAdmin(user.email)
        })));
    } catch (error) {
        console.error("Error retrieving users for superadmin:", error);
        res.status(500).json({ message: "Could not retrieve users" });
    }
};

const updateRole = async (req, res) => {
    const { userId, newRole } = req.body || {};
    const validRoles = ["User", "Admin", "Super-Admin"];
    if (typeof userId !== "string" || !mongoose.isValidObjectId(userId) || !validRoles.includes(newRole)) {
        return res.status(400).json({ message: "A valid userId and role are required" });
    }

    try {
        const user = await User.findById(userId);
        if (!user) return res.status(404).json({ message: "User not found" });
        if (isConfiguredAdmin(user.email) && newRole !== "Super-Admin") {
            return res.status(403).json({ message: "Configured superadmin roles cannot be changed" });
        }
        if (newRole === "Super-Admin" && !isConfiguredAdmin(req.user.email)) {
            return res.status(403).json({ message: "Forbidden: cannot assign Super-Admin role" });
        }
        user.role = newRole;
        await user.save();
        res.status(200).json({ message: "User role updated successfully" });
    } catch (error) {
        console.error("Error updating user role:", error);
        res.status(500).json({ message: "Could not update user role" });
    }
}

export { createESP32Credentials, getUsers, updateRole };