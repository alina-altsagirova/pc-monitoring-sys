# pc-monitoring-sys
# PC Monitoring System

A lightweight system monitoring application with a C++ backend and a TypeScript frontend, utilizing WebSockets for real-time data transfer.

## Features

- **Resource Monitoring:** Tracks system metrics using `libstatgrab`.
- **Real-time Communication:** Uses WebSockets for low-latency frontend-backend synchronization.
- **Modern Tech Stack:** Built with C++17 and compiled TypeScript.

## Tech Stack

- **Backend:** C++17, CMake, Boost (System), nlohmann/json, libstatgrab.
- **Frontend:** TypeScript (compiled to ES2020), HTML/JS.

## Prerequisites

Ensure you have the following installed on your system:
- **CMake** (v3.17 or higher)
- **C++17 Compatible Compiler** (GCC, Clang, or MSVC)
- **TypeScript Compiler (`tsc`)** available in your PATH
- **Libraries:** `libstatgrab`, `Boost`, `nlohmann_json`

## Getting Started

### 1. Clone the Repository
```bash
git https://github.com/alina-altsagirova/pc-monitoring-sys.git
cd pc_monitoryng_sys
```

### 2. Build the Project
The CMake configuration automatically compiles the TypeScript frontend and copies the assets during the build process.

```bash
mkdir build && cd build
cmake ..
make 
```

### 3. Run the Application
After a successful build, run the generated executable:
```bash
./pc_monitoryng_sys
```
