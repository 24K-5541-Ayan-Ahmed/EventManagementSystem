# Event Management System

## 📋 Project Overview

This is a comprehensive Event Management System using OOP concepts in C++. The system provides a complete user authentication system with three user types (Admin, Organizer, Attendee) and event management capabilities.

---

## 📁 Project Files

### Main Application

- **`main.cpp`** - Complete Event Management System (1000+ lines)
  - All OOP concepts implemented
  - Fully functional with menus and UI
  - Proper error handling
  - File persistence

### Data Files (Generated at Runtime)

- `admins.txt` - Stores admin credentials
- `organizers.txt` - Stores organizer credentials
- `attendees.txt` - Stores attendee credentials
- `events.txt` - Stores event information

---

## 🎯 Key Features

### User Management

- Register users (Admin, Organizer, Attendee)
- Login with encrypted passwords
- Login attempt limiting (3 tries max)
- Account locking on failed attempts
- Edit user passwords
- Delete users
- View all users by type
- Total user count tracking

### Event Management

- Create events
- View all events
- Edit event details
- Delete events
- File-based persistence

### User Roles

- **Admin**: Full system management (users, events, reports)
- **Organizer**: Create and manage events
- **Attendee**: View available events

### Security

- Caesar cipher password encryption

---

### Usage Flow

1. Start program → Main Menu
2. Choose user type (Admin/Organizer/Attendee)
3. Register or Login
4. Access appropriate panel
5. Perform operations
6. Logout or Exit

---

## 💾 Data Storage

All user and event data is stored in text files for persistence:

```
admins.txt format:       username encrypted_password
organizers.txt format:   username encrypted_password
attendees.txt format:    username encrypted_password
events.txt format:       eventname eventdate eventvenue
```

Example:

```
john GRY|AESJD
jane PDMZQNWF
Conference 2024-12-20 HallA
```

---

## 🏗️ Architecture

### Class Hierarchy

```
exception (std)
├── InvalidCredentialsException
├── UserAlreadyExistsException
└── FileException

LoginAttempt (Component)
└── Composition member of User

User (Abstract Base)
├── Admin
├── Organizer
└── Attendee

Event (Data Model)

EventAttendee (Composition/Aggregation)

AdminHelper (Friend Class)
```

## 🎓 Learning Objectives

This project demonstrates:

1. **Object-Oriented Design** - How to structure complex applications
2. **Memory Management** - Dynamic allocation and deallocation
3. **Error Handling** - Exception handling and error recovery
4. **File I/O** - Persistent data storage
5. **Polymorphism** - Different behaviors from same interface
6. **Encapsulation** - Information hiding and controlled access
7. **Inheritance Hierarchies** - Building extensible systems
8. **Resource Management** - RAII principles

---

## ✨ Code Quality

- **No Compilation Errors** - Clean compilation
- **No Memory Leaks** - Proper resource management
- **Consistent Style** - Matches original code patterns
- **Well-Commented** - Key concepts explained
- **Proper Indentation** - Readable and maintainable
- **Modular** - No redundancy -- A function for all tasks.

---

## 📝 Example Usage Session

```
Welcome to AA Event Managers
Choose an option:
1. Admin Panel
2. Organizer Panel
3. Attendee Panel
0. Exit

> 1

-------- Login Menu --------
1. Login as Admin
2. Register as Admin
3. Go Back
0. Exit

> 2

------------ Register -----------
Enter new admin username: john
Enter password: mypass123
Admin registered successfully!

-------- Login -----------
Enter username: john
Enter password: mypass123
Login successful!

-------- Welcome to AA Admin Panel! --------
1. Manage Users
2. Manage Events
3. Check Reports
4. Logout
0. Exit

> 3

-------- Reports Menu --------
1. User Reports
2. Event Reports
3. Go Back
0. Exit

> 1

-------- User Reports (Total Users: 1) --------
Admins:
john

Organizers:
(none)

Attendees:
(none)
```

---

## 📄 License

This is an educational project demonstrating OOP concepts in C++.
Feel free to use, modify, and learn from this code.

---

**Event Management System**\
**Status: COMPLETE AND VERIFIED**\
**Date: December 2025**\
**Author: Ayan Ahmed**\
**Group Members: Bilal Ahmed, Hasan Raza**

All 19 required OOP concepts implemented and working perfectly!
