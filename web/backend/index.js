import express from 'express'
import cookieParser from "cookie-parser"
import esp32Routes from "./routes/esp32.js";
import userRoutes from "./routes/user.js";
import cors from "cors"
import { config } from "dotenv";
import { join, dirname } from "path";
import { fileURLToPath } from "url";

const __dirname = dirname(fileURLToPath(import.meta.url));

config();
const app = express();

app.use(cors());
app.use(express.json())
app.use(express.urlencoded({ extended: true }))
app.use(cookieParser())

// Serve static frontend files (smart-park-assist.html, admin.html, etc.)
app.use(express.static(join(__dirname, "../frontend")));

app.get('/', (req, res) => { res.redirect('/smart-park-assist.html') })
app.use("/api/esp32", esp32Routes);
app.use("/api/user", userRoutes);

if (process.env.NODE_ENV !== 'production') {
  const PORT = process.env.PORT || 3000;
  app.listen(PORT, () => console.log(`Server running on port ${PORT}`));
}

export default app;