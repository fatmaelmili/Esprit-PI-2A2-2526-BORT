# 🚀 Bort — Smart Fishing Port

<p align="center">
  <img src="https://img.shields.io/badge/C++-C++11-blue.svg" />
  <img src="https://img.shields.io/badge/Qt-Widgets-green.svg" />
  <img src="https://img.shields.io/badge/Database-Oracle-red.svg" />
  <img src="https://img.shields.io/badge/Build-MinGW-orange.svg" />
  <img src="https://img.shields.io/badge/Platform-Windows%20%7C%20Linux-lightgrey.svg" />
</p>

---

## 📌 Overview

**Bort** is a desktop application developed in **C++ (C++11) with Qt Creator**, designed to simulate and manage a **Smart Fishing Port System**.

It provides a modern digital solution for managing:
- 🌊 Fishing zones
- 👤 Staff 
- 👤clients
- 📦 Stock & Equipments management

The system implements full **CRUD operations (Create, Read, Update, Delete)** to ensure dynamic and efficient data handling.

A robust **Oracle Database** is used to ensure secure and persistent data storage.

The UI is built using **Qt Widgets** and enhanced with **QSS styling** for a modern and intuitive user experience.

---

## 🎯 Project Goals

- Digitalize port management operations
- Centralize fishing zone and resource tracking
- Provide a clean and interactive desktop interface
- Ensure data reliability through Oracle DB integration

---

## 🧰 Tech Stack

| Layer | Technology |
|------|------------|
| Language | C++ (C++11) |
| UI Framework | Qt Widgets (Qt Creator) |
| Database | Oracle SQL Developer |
| Compiler | MinGW (GCC) |
| Styling | Qt Style Sheets (QSS) |
| Version Control | Git / GitHub |

---

## ⚙️ Prerequisites

Before running the project, ensure you have:

- Qt Creator (Qt 5.x recommended)
- MinGW Compiler (bundled with Qt or standalone)
- Oracle Database + SQL Developer
- Oracle Qt Driver (QOCI)
- Git installed

---

## 📥 Installation

```bash
git clone https://github.com/fatmaelmili/Esprit-PI-2A2-2526-BORT.git
cd Esprit-PI-2A2-2526-BORT
```

---
---

## 🖼️ OpenCV Integration (Optional Advanced Feature)

To extend the capabilities of the system, **OpenCV** can be integrated for image processing and smart visual analysis.

This module is optional but allows future upgrades toward:
- 🎥 Camera-based monitoring of fishing zones  
- 🌊 Water level detection using image analysis  
- 🤖 Smart detection systems (AI-ready extension)  
- 📊 Visual surveillance and data processing  

---

## 📥 OpenCV Installation

### 🔹 Step 1 — Download OpenCV
Download the official prebuilt version from:
https://opencv.org/releases/

Choose a Windows package such as:
`opencv-4.x.x-vc14_vc15.exe`

---

### 🔹 Step 2 — Extract OpenCV

Extract the archive to a simple directory:
C:\opencv
After extraction, you should see:
C:\opencv\build\x64\vc15\
## ⚙️ Environment Configuration

### 🔹 Add OpenCV to System PATH

Add the following path to your Windows environment variables:
C:\opencv\build\x64\vc15\bin

This step ensures that OpenCV DLLs are accessible at runtime.

---

## 🧠 CMake Configuration (Optional Advanced Build)

If you are compiling OpenCV separately or using external modules:

```cmake
cmake_minimum_required(VERSION 3.10)
project(BortSmartPort)

set(CMAKE_CXX_STANDARD 11)

find_package(OpenCV REQUIRED)

include_directories(${OpenCV_INCLUDE_DIRS})

add_executable(Bort main.cpp)

target_link_libraries(Bort ${OpenCV_LIBS})
```
##▶️ Build Commands
mkdir build
cd build
cmake ..
cmake --build .

INCLUDEPATH += C:/opencv/build/include

LIBS += -LC:/opencv/build/x64/vc15/lib \
        -lopencv_core \
        -lopencv_imgproc \
        -lopencv_highgui \
        -lopencv_imgcodecs

## 📂 Project Opening

1. Open **Qt Creator**
2. Click **File → Open File or Project**
3. Select the `.pro` file
4. Configure kit (MinGW recommended)

---

## ▶️ Running the Project

Inside Qt Creator:
- Click **Run (▶)**

---

## 🗄️ Database Configuration

Set your Oracle database credentials in the configuration file:

```
DB_HOST=localhost
DB_NAME=your_database_name
DB_USER=your_username
DB_PASSWORD=your_password
```

---

## 🧪 Build (Manual Option)

```bash
qmake
mingw32-make
```
mkdir build && cd build
cmake ..
make
./nom-executable

---

## 🎥 Demo

👉 https://www.youtube.com/watch?v=Ps3Ip5llBog

---

## 🏆 Key Features

- ✔ Full CRUD system
- ✔ Real-time data management
- ✔ Oracle database integration
- ✔ Responsive Qt UI
- ✔ Styled modern interface (QSS)
- ✔ Modular C++ architecture

---

## 📌 Notes

- Developed using **C++11 standard**
- Fully compatible with **Windows (MinGW)**
- Designed for academic presentation & real-world simulation
- Structured for scalability and maintainability

---

<p align="center">
  <b>Made with 💡 for Smart Port Innovation</b>
</p>
