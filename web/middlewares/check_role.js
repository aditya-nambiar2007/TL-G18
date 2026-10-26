import jwt from "jsonwebtoken";
import { User } from "../db/db.js";

const roleHierarchy = { User: 1, Admin: 2, "Super-Admin": 3 };
/*
* Checks if the user has the required role to access a route. If the user's role is lower than the required role, it returns a 401 Unauthorized response. If the user's role is equal to or higher than the required role, it allows the request to proceed.
* @param {string} role - The required role to access the route.
*/
export const check_role = (role) => async (req, res, next) => {
  const token = req.cookies?.token;

  if (!token) return res.status(401).json({ message: "Unauthorized: no token provided" });

  try {
    const decoded = jwt.verify(token, process.env.JWT_SECRET || "supersecretkey");
    if (process.env.ADMINS.split(',').includes(decoded?.email)) {
      req.user = { email: decoded.email, role: "Super-Admin" };
    }
    if (!decoded || !decoded.id) return res.status(401).json({ message: "Unauthorized: invalid token payload" });

    const user = await User.findById(decoded.id);
    delete user.password;
    delete user.salt;
    if (!user || (roleHierarchy[user.role] ?? 0) < (roleHierarchy[role] ?? Infinity)) {
      return res.status(401).json({ message: "Unauthorized: role mismatch" });
    }


    req.user = user;
    return next();
  } catch (error) {
    return res.status(401).json({ message: "Unauthorized: invalid token" });
  }
};

export default check_role;