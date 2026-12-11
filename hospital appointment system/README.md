# Hospital Appointment Scheduling System

## Project Description
The Hospital Appointment Scheduling System is a simple menu-driven C++ project. It stores patient details, books appointments, manages the waiting list, and gives emergency patients priority.

## Features
- Register a patient
- Book an emergency or normal appointment
- View registered patients
- View waiting appointments
- Search for a patient by ID
- Cancel a waiting appointment
- Call the next patient
- Exit the program

## DSA Concepts Used
1. **Linked List:** Stores registered patient records. Each patient node points to the next patient.
2. **Queue:** Stores normal appointments in First In, First Out (FIFO) order.
3. **Priority Queue:** Stores emergency appointments so they are called before normal appointments. Emergency appointments are handled in the order they were added.

## Technologies Used
- C++
- Standard C++ Library (`queue`, `vector`, `string`, and `iostream`)

## Basic Usage
1. Select **1** to register a patient and enter a unique patient ID.
2. Select **2** to book an appointment for that registered patient.
3. Choose **Emergency** or **Normal**.
4. Select **4** to see waiting appointments.
5. Select **7** to call the next patient. Emergency appointments are called first; otherwise, the normal queue is served.
6. Use **5** to search by patient ID or **6** to cancel a waiting appointment.

## Student Details
- **Student Name:** Jagdish sharma
- **RTU Roll No.:** 24EJECA015
- **Assigned Project:** Hospital Appointment Scheduling System

## Note
This is an educational DSA project. It stores data in memory while the program is running; the records are not saved after the program closes.
