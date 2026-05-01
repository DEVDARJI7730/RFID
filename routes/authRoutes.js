const express = require("express");
const jwt = require("jsonwebtoken");
const User = require("../models/User");
const sendOTP = require("../config/email");

const router = express.Router();


/* SEND OTP */

router.post("/send-otp", async(req,res)=>{

 try{

 const {email} = req.body;

 if(!email)
  return res.status(400).json({message:"Email required"});


 let user = await User.findOne({email});

 if(!user){
  user = await User.create({email});
 }

 const otp = Math.floor(100000 + Math.random()*900000);

 user.otp = otp;
 user.otpExpire = Date.now() + 300000;

 await user.save();

 await sendOTP(email,otp);

 res.json({message:"OTP sent successfully"});

 }catch(err){
  console.log(err);
  res.status(500).json({message:"Server error"});
 }

});



/* VERIFY OTP */

router.post("/verify-otp", async(req,res)=>{

 try{

 const {email,otp} = req.body;

 const user = await User.findOne({email});

 if(!user)
  return res.status(400).json({message:"User not found"});

 if(user.otp != otp)
  return res.status(400).json({message:"Invalid OTP"});

 if(user.otpExpire < Date.now())
  return res.status(400).json({message:"OTP expired"});


 const token = jwt.sign(
  {id:user._id},
  process.env.JWT_SECRET,
  {expiresIn:"1d"}
 );

 res.json({token});

 }catch(err){
  res.status(500).json({message:"Server error"});
 }

});


module.exports = router;