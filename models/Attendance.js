const mongoose = require("mongoose")

const schema = new mongoose.Schema({
 name:String,
 rfid:String,
 entry:Date,
 exit:Date,
 status:{type:String,default:"Outside"},
 date:String
},{timestamps:true})

module.exports = mongoose.model("Attendance",schema)