import { Esp32LogIn } from "../db/db.js";
import { hashPassword, newESP32 } from "../utils/password.js";
import { User } from "../db/db.js";

const createESP32Credentials = async (req, res) => {
    const { password, salt } = newESP32();
    const device = await new Esp32LogIn({
        password: hashPassword(password, salt),
        salt
    }).save();
    res.status(201).json({ id: device._id, password });
};

const updateRole = async (req, res) => {
    const { userId, newRole } = req.body;
    const user = await User.findById(userId);
    if (!user) return res.status(404).json({ message: "User not found" });
    if(newRole == "Super-Admin" && !process.env.ADMINS.split(',').includes(req.user.email)) return res.status(403).json({ message: "Forbidden: cannot assign Super-Admin role" });
    user.role = newRole;
    await user.save();
    res.status(200).json({ message: "User role updated successfully" });
}

export { createESP32Credentials, updateRole };