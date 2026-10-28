import { User } from "../db/db.js"
import jwt from "jsonwebtoken";
import { comparePassword, hashPassword, randomSalt } from "../utils/password.js";
import { sseHandler } from "../utils/sse.js";
import { isConfiguredAdmin } from "../utils/roles.js";

const signup = async (req, res) => {
    const { email, password } = req.body;
    if (!email || !password) return res.status(400).json({ message: "Bad Request: missing required fields" });
    const salt = randomSalt()

    try {
        await new User({
            email,
            salt,
            password: hashPassword(password, salt),
            role: 'User'
        }).save();
        res.status(201).json({ message: "Account created successfully" });
    } catch (error) {
        if (error.code === 11000) {
            return res.status(409).json({ message: "An account with this email already exists" });
        }
        console.error("Error creating user account:", error);
        res.status(500).json({ message: "Could not create account" });
    }
}
const login = async (req, res) => {
    const { email, password } = req.body;
    const user = await User.findOne({ email });
    if (!user) return res.status(401).json({ message: "Unauthorized: user not found" });
    if (!comparePassword(password, user.password, user.salt)) return res.status(401).json({ message: "Unauthorized: invalid password" });

    const token = jwt.sign({ id: user._id, email: user.email, role: user.role }, process.env.JWT_SECRET || "supersecret", { expiresIn: '1h'});
    res.cookie("token", token, { httpOnly: true, secure: process.env.NODE_ENV === "production" });
    res.redirect('/dashboard');
}

const getUserInfo = async (req, res) => {
    const token = req.cookies?.token;
    if (!token) return res.status(401).json({ message: "Unauthorized: no token provided" });

    try {
        const decoded = jwt.verify(token, process.env.JWT_SECRET || "supersecret");
        const user = await User.findById(decoded.id);
        if (!user) return res.status(404).json({ message: "User not found" });
        res.json({
            email: user.email,
            role: isConfiguredAdmin(user.email) ? "Super-Admin" : user.role
        });
    } catch (error) {
        res.status(401).json({ message: "Unauthorized: invalid token" });
    }
}

const logout = (req, res) => {
    res.clearCookie("token");
    res.redirect('/login');
}

export { signup, login, getUserInfo, logout, sseHandler };