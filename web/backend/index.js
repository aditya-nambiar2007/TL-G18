import express from 'express'
import cookieParser from "cookie-parser"
import esp32Routes from "./routes/esp32.js";
import userRoutes from "./routes/user.js";
import { config } from "dotenv";

config();
const app = express();

app.use(express.json())
app.use(express.urlencoded({ extended : true }))
app.use(cookieParser())

app.use("/api/esp32", esp32Routes);
app.use("/api/user", userRoutes);

const port = process.env.PORT || 3000;
app.listen(port, () => console.log(`Server listening on port ${port}`));