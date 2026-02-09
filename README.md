# Prisoner Visiting System (C Project)

## Description
A console-based application developed in C that manages prisoner visit requests by allowing visitors to register, log in, submit visit or temporary release requests, and track their status while admins verify and approve or deny requests.

## Features
- Visitor and Admin Signup/Login
- Unique Visitor ID generation
- In-jail visit request system
- Off-jail request system
- Admin verification
- Request status tracking

## Technologies Used
- C Programming Language  
- Standard C Libraries  

## User Roles

### Visitor
- Register and login
- Submit visit or release requests
- Check request status

### Admin
- Register and login
- Verify pending requests
- Approve or deny requests

## How to Run

gcc prisoner.c -o prisoner  
./prisoner  

## Project Flow

Signup → Login → Request → Verification → Status Check  

## Future Enhancements
- File-based storage
- Password encryption
- Date and time slot booking
- GUI interface

## Conclusion
This project demonstrates structured programming concepts, authentication, and request management in C.
