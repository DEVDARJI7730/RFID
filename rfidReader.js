const { SerialPort } = require("serialport");
const { ReadlineParser } = require("@serialport/parser-readline");
const axios = require("axios");

const port = new SerialPort({
 path: "COM9",   // your Arduino port
 baudRate: 9600
});

const parser = port.pipe(new ReadlineParser({ delimiter: "\r\n" }));

console.log("RFID Reader Connected");

/* CARD DATABASE */

const users = {
 "ECD80F05": "Harshil",
 "6302A714": "Krish",
 "73E6C214": "Dev",
 "43FCBA14": "Sujal",
 "8382A714": "Parth",
 "E37EBF14": "Rishi"
};

parser.on("data", async (uid) => {

 uid = uid.trim().toUpperCase();

 const name = users[uid] || "Unknown";

 console.log("Card:", uid, "User:", name);

 try {

  await axios.post("http://localhost:5000/api/attendance/scan", {

   rfid: uid,
   name: name

  });

  console.log("Attendance sent");

 } catch (err) {

  console.log("Server error");

 }

});