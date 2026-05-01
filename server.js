require("dotenv").config();

const express = require("express");
const mongoose = require("mongoose");
const cors = require("cors");
const path = require("path");

const authRoutes = require("./routes/authRoutes");
const attendanceRoutes = require("./routes/attendanceRoutes");

const app = express();

app.use(cors());
app.use(express.json());

/* DATABASE */

mongoose.connect(process.env.MONGO_URI)
.then(()=>console.log("MongoDB connected"))
.catch(err=>console.log(err));


/* ROUTES */

app.use("/api/auth", authRoutes);
app.use("/api/attendance", attendanceRoutes);


/* FRONTEND */

app.use(express.static(path.join(__dirname,"public")));


/* START SERVER */

const PORT = process.env.PORT || 5000;

app.listen(PORT,()=>{
 console.log("Server running on port",PORT);
});


/* RFID HARDWARE */

require("./rfidReader");