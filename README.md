# 📞 TrieConnect Phonebook — Full-Stack Web Application

> A high-performance phonebook system powered by a **Trie data structure** in C++, served via a REST API, with a stunning glassmorphism web frontend.

![C++](https://img.shields.io/badge/C++-11-blue?style=for-the-badge&logo=cplusplus)
![REST API](https://img.shields.io/badge/REST-API-green?style=for-the-badge)
![HTML5](https://img.shields.io/badge/HTML5-Frontend-orange?style=for-the-badge&logo=html5)
![Status](https://img.shields.io/badge/Status-Complete-brightgreen?style=for-the-badge)

---

## 🌟 Overview

This project demonstrates a **full-stack application** built entirely from scratch — from the low-level memory management in C++ to the pixel-perfect frontend design. The backend uses a **Trie (prefix tree)** for O(L) autocompletion, where L is the length of the search prefix, making lookups near-instantaneous.

### Architecture Diagram

```
┌──────────────────────────────────────────────────────────────┐
│                    BROWSER (Frontend)                        │
│  ┌─────────────────────────────────────────────────────┐     │
│  │  Glassmorphism UI · DiceBear Avatars · QR Codes     │     │
│  │  Country Flags · Toast Notifications · Dashboard    │     │
│  └───────────────────────┬─────────────────────────────┘     │
│                          │  HTTP fetch()                     │
├──────────────────────────┼───────────────────────────────────┤
│                    C++ REST API                              │
│  ┌───────────────────────▼─────────────────────────────┐     │
│  │  cpp-httplib Server (port 8080)                     │     │
│  │  Routes: /api/search · /api/add · /api/edit         │     │
│  │          /api/delete                                │     │
│  └───────────────────────┬─────────────────────────────┘     │
│                          │                                   │
│  ┌───────────────────────▼─────────────────────────────┐     │
│  │  Trie Data Structure (in-memory, O(L) lookups)      │     │
│  │  TrieNode → children map → Contact struct           │     │
│  └───────────────────────┬─────────────────────────────┘     │
│                          │                                   │
│  ┌───────────────────────▼─────────────────────────────┐     │
│  │  contacts_db.txt (pipe-delimited persistent store)  │     │
│  └─────────────────────────────────────────────────────┘     │
└──────────────────────────────────────────────────────────────┘
```

---

## ✨ Features

### Backend (C++)
| Feature | Description |
|---------|-------------|
| **Trie Autocomplete** | O(L) prefix-based contact search using a custom Trie implementation |
| **CRUD Operations** | Create, Read, Update, Delete contacts via REST API endpoints |
| **File Persistence** | All contacts saved to `contacts_db.txt` and reloaded on startup |
| **JSON Serialization** | Request/response handled via `nlohmann/json` library |
| **Memory Management** | Custom destructors with recursive cleanup to prevent memory leaks |

### Frontend (HTML/CSS/JS)
| Feature | Description |
|---------|-------------|
| **Glassmorphism UI** | Dark-mode frosted glass design with animated gradient background |
| **Real-time Search** | Instant autocomplete as you type, powered by the C++ Trie |
| **DiceBear Avatars** | Unique robot avatars auto-generated for each contact |
| **QR Code VCard** | Scannable QR codes to save contacts directly to your phone |
| **Country Flags** | Auto-detected flags based on international phone code prefix |
| **Toast Notifications** | Animated slide-in notifications replacing browser alerts |
| **Live Dashboard** | Real-time stats: total contacts, countries, emails, server status |
| **CSV Export** | One-click download of all contacts as an Excel-compatible CSV file |
| **Delete Confirmation** | Beautiful 3D animated modal instead of default browser dialog |
| **Regex Validation** | Phone and email format validation before submission |

### External APIs Used (All 100% Free)
| API | Purpose |
|-----|---------|
| [DiceBear](https://dicebear.com) | Procedurally generated contact avatars |
| [QR Server](https://goqr.me/api/) | QR code image generation for VCard data |
| [FlagCDN](https://flagcdn.com) | Country flag images based on phone prefix |
| [Google Fonts](https://fonts.google.com) | Inter typeface for modern typography |

---

## 🛠️ Tech Stack

| Layer | Technology |
|-------|-----------|
| **Language** | C++11 |
| **HTTP Server** | [cpp-httplib](https://github.com/yhirose/cpp-httplib) (header-only) |
| **JSON** | [nlohmann/json](https://github.com/nlohmann/json) (header-only) |
| **Frontend** | Vanilla HTML5, CSS3, JavaScript (ES6) |
| **Data Structure** | Trie (Prefix Tree) |
| **Compiler** | MinGW G++ |
| **Persistence** | Flat-file database (`contacts_db.txt`) |

---

## 📁 Project Structure

```
phonebook_system/
├── Contact.h              # Contact struct definition
├── TrieNode.h             # Trie node with children map & contact data
├── Phonebook.h            # Phonebook class interface
├── Phonebook.cpp          # Trie operations: insert, search, delete, autocomplete
├── server.cpp             # REST API server with cpp-httplib routes
├── main.cpp               # CLI version of the phonebook (standalone)
├── httplib.h              # Header-only HTTP library
├── json.hpp               # Header-only JSON library
├── contacts_db.txt        # Persistent contact storage (pipe-delimited)
├── build.bat              # Compile & run script
├── Launch_Phonebook.bat   # One-click launcher (build + open browser)
├── public/
│   ├── index.html         # Complete frontend (HTML + CSS + JS)
│   └── bg.png             # AI-generated background image
└── README.md              # This file
```

---

## 🚀 Quick Start

### Prerequisites
- **MinGW G++** (or any C++ compiler with C++11 support)
- **Google Chrome** (or any modern browser)

### Option 1: One-Click Launch
```bash
# Simply double-click this file on your Desktop:
Launch_Phonebook.bat
```
This will compile the server, start it, and open the browser automatically.

### Option 2: Manual Setup
```bash
# Step 1: Compile the server
g++ server.cpp Phonebook.cpp -o phonebook_server.exe -std=c++11 -lws2_32 -lwsock32

# Step 2: Run the server
./phonebook_server.exe

# Step 3: Open your browser to:
# http://localhost:8080
```

---

## 🔌 API Documentation

All endpoints are served on `http://localhost:8080`.

### `GET /api/search?q={prefix}`
Returns contacts matching the prefix (autocomplete).

**Request:** `GET /api/search?q=joh`

**Response:**
```json
[
  {
    "firstName": "John",
    "lastName": "Doe",
    "phone": "+1 555-0101",
    "email": "john@example.com"
  }
]
```

### `POST /api/add`
Add a new contact to the Trie.

**Body:**
```json
{
  "firstName": "Jane",
  "lastName": "Smith",
  "phone": "+44 7911-123456",
  "email": "jane@email.com"
}
```

### `POST /api/edit`
Update an existing contact's phone or email.

**Body:**
```json
{
  "name": "Jane Smith",
  "phone": "+44 7911-999999",
  "email": "jane.new@email.com"
}
```

### `POST /api/delete`
Delete a contact from the Trie.

**Body:**
```json
{
  "name": "Jane Smith"
}
```

---

## 🧠 Data Structure: How the Trie Works

```
Root
 ├── 'j' ──► 'o' ──► 'h' ──► 'n' ──► [Contact: John Doe, +1 555-0101]
 │                            └──► 'a' ──► 'n' ──► 'e' ──► [Contact: Johane...]
 ├── 'a' ──► 'l' ──► 'i' ──► 'c' ──► 'e' ──► [Contact: Alice Smith]
 └── 'r' ──► 'a' ──► 'h' ──► 'u' ──► 'l' ──► [Contact: Rahul Sharma]
```

- **Insert:** O(L) — traverse character by character, create nodes as needed
- **Search:** O(L) — follow the character path to find matches
- **Autocomplete:** O(L + N) — find prefix node, then DFS to collect all descendants
- **Delete:** O(L) — recursive cleanup of unused nodes to prevent memory leaks

Where **L** = length of the name, **N** = number of matching results.

---

## 📊 Complexity Analysis

| Operation | Time Complexity | Space Complexity |
|-----------|----------------|-----------------|
| Insert | O(L) | O(L) per contact |
| Exact Search | O(L) | O(1) |
| Autocomplete | O(L + N) | O(N) results |
| Delete | O(L) | O(L) recursion stack |
| Display All | O(Total Chars) | O(N) |

---

## 🎨 Design Philosophy

The frontend follows modern web design principles:
- **Glassmorphism** — Frosted glass panels with `backdrop-filter: blur()`
- **Dark Mode** — Eye-friendly color palette with purple/blue accent gradients
- **Micro-animations** — Staggered card entries, hover lifts, pulse glows
- **3D Modals** — Perspective-based flip-in animations with floating particles
- **Progressive Enhancement** — Core functionality works without external APIs

---

## 📝 License

This project is open source and available for educational purposes.

---

<p align="center">
  Built with ❤️ using C++ and pure web technologies
</p>


# TrieConnect Phonebook

## 1. What is this project?
This is a **High-Performance Phonebook Management System**. At its core, it relies upon an advanced C++ algorithmic data structure called a **Trie (Prefix Tree)**. Tries are famous in computer science for searching through thousands of string records in a matter of milliseconds. It provides an impressive $O(L)$ time complexity for autocomplete and lookup functionality.

## 2. Architecture Upgrade
What started as a raw, text-based C++ command-line tool was completely overhauled into a modern **Full-Stack Web Application**. The user interface (UI) features a dynamic, animated Dark Mode with "Glassmorphism" styling built entirely on HTML, CSS, and asynchronous JavaScript.

## 3. The Custom REST API
Instead of relying on third-party web services, this project hosts its own internal **REST API**. 
By utilizing the `cpp-httplib` and `nlohmann/json` libraries, the `server.cpp` file acts as an HTTP Web Server. 
* When you type in the website's search bar, Javascript instantly sends an unseen data packet (JSON) to your custom C++ `/api/search` or `/api/add` endpoints.
* The C++ code catches that packet, instantly traverses the Trie array in memory, and shoots the contact data back to the website.

## 4. Where is it Deployed? (Localhost Explained)
This project is currently deployed locally on your physical machine. It is not hosted on the global internet.
* **Localhost** is the universal networking term for *"my own computer."*
* **Port 8080** is a specific numeric "doorway" on your network.
* When you open your Web Browser and type `http://localhost:8080`, your browser knocks on door 8080, and your C++ program answers, handing the browser the `index.html` website!

## 5. The Command Prompt's Role
The black terminal window (PowerShell) is the "engine room" of the web server. 
1. We used it to download an updated **MinGW-w64 G++ Compiler** directly to the operating system using the MSYS2 package manager.
2. We use it to compile the raw C++ `.cpp` files into an executable `.exe`.
3. When the `.exe` script is running, the terminal actually **becomes the active server**. It holds the entire Trie data structure mapped out in its active RAM memory. **If you close that black terminal window, the website crashes entirely**, because the C++ brain has been unplugged!
