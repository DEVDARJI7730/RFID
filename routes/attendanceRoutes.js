const express = require("express")
const Attendance = require("../models/Attendance")
const {protect} = require("../middleware/authMiddleware")
const {Parser} = require("json2csv")

const router = express.Router()

router.get("/all",protect,async(req,res)=>{
 const data = await Attendance.find().sort({createdAt:-1})
 res.json(data)
})

router.post("/scan",async(req,res)=>{

 const {rfid,name} = req.body

 const today = new Date().toISOString().split("T")[0]

 let rec = await Attendance.findOne({rfid,date:today})

 if(!rec){

  rec = await Attendance.create({
   rfid,
   name:name||"Student",
   entry:new Date(),
   status:"Inside",
   date:today
  })

 }
 else if(rec.status==="Inside"){

  rec.exit=new Date()
  rec.status="Outside"
  await rec.save()

 }
 else{

  rec.entry=new Date()
  rec.exit=null
  rec.status="Inside"
  await rec.save()

 }

 res.json(rec)

})


router.get("/export",protect,async(req,res)=>{

 const data = await Attendance.find().lean()

 const parser = new Parser()
 const csv = parser.parse(data)

 res.header("Content-Type","text/csv")
 res.attachment("attendance.csv")
 res.send(csv)

})

module.exports = router