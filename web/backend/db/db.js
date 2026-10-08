import mongoose from "mongoose";
import { config } from "dotenv";

config();

const MONGO_URI = process.env.MONGO_URI;

if (!MONGO_URI) {
  console.warn("MONGO_URI is not defined. Please add it to your .env file.");
}

mongoose
  .connect(MONGO_URI)
  .then(() => console.log("Connected to MongoDB"))
  .catch((err) => console.error("Error connecting to MongoDB:", err));

const entryLogSchema = new mongoose.Schema({
  task: { type: String, required: true, enum: ["Entry", "Exit"] },
  time: { type: Date, default: Date.now },
  slotsAvailable: { type: Number }
});

const parkingLogSchema = new mongoose.Schema({
  parkingSlotId: { type: Number, required: true },
  task: { type: String, required: true, enum: ["Entry", "Exit"] },
  time: { type: Date, default: Date.now }
});

const esp32LogInSchema = new mongoose.Schema({
  id: { type: String, required: true, unique: true },
  password: { type: String, required: true },
  salt: { type: String, required: true }
});

const userSchema = new mongoose.Schema({
  email: { type: String, required: true, unique: true },
  password: { type: String, required: true },
  salt: { type: String, required: true },
  role: { type: String, required: true, enum: ["User", "Admin", "Super-Admin"] }
});

export const EntryLog = mongoose.model("EntryLog", entryLogSchema);
export const ParkingLog = mongoose.model("ParkingLog", parkingLogSchema);
export const Esp32LogIn = mongoose.model("Esp32LogIn", esp32LogInSchema);
export const User = mongoose.model("User", userSchema);
export default mongoose;