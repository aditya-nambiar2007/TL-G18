import express from 'express'
import cookieParser from "cookie-parser"
import esp32Routes from "./routes/esp32.js";
import userRoutes from "./routes/user.js";
import cors from "cors"
import { config } from "dotenv";

config();
const app = express();

const loggingMiddleware = (req, res, next) => {
    if (req.method === "POST") {
        console.log(req.method + "    " + req.path);
        console.table(req.body);
        next();
    }
    else next();
}
app.use(cors());
app.use(express.json())
app.use(express.urlencoded({ extended: true }))
app.use(cookieParser())
app.use(loggingMiddleware)

app.get('/', (req, res) => { res.status(200).send("AMN") })
app.use("/api/esp32", esp32Routes);
app.use("/api/user", userRoutes);

const port = process.env.PORT || 3000;
app.listen(port, () => console.log(`Server listening on port ${port}`));