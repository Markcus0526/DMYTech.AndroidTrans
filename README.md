# Mobile Transfer Application

A comprehensive desktop application for transferring data between mobile devices (iOS and Android) and Windows PCs. The application enables backup, restore, and management of contacts, messages, photos, music, videos, apps, and more.

## Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Project Structure](#project-structure)
- [Technology Stack](#technology-stack)
- [Installation](#installation)
- [Usage Guide](#usage-guide)
- [Building from Source](#building-from-source)
- [Architecture](#architecture)
- [Supported Data Types](#supported-data-types)
- [License](#license)

---

## Overview

Mobile Transfer Application is a powerful tool designed to facilitate seamless data transfer between mobile devices and Windows computers. The application consists of two main components:

1. **MobileTools (PC Application)** - A Windows desktop application written in C++/MFC
2. **ChuanShuAgent (Android Agent)** - An Android application that runs on mobile devices

The PC application communicates with the Android agent via TCP sockets to perform various data transfer operations including backup, restore, and synchronization of mobile data.

---

## Features

### Core Features

- **Device Connection**
  - Automatic device detection via ADB (Android Debug Bridge)
  - Support for both iOS and Android devices
  - USB and wireless connection support
  - Device information display (model, serial number, firmware version, etc.)

- **Data Backup**
  - Contacts backup
  - SMS/Messages backup
  - Notes backup
  - Calendar events backup
  - Call history backup
  - Music library backup
  - Video library backup
  - Photo library backup
  - Application backup
  - Voice memo backup
  - Camera roll backup

- **Data Restore**
  - Restore all backed up data to device
  - Selective restore by data type
  - Import from iTunes backup format

- **Media Management**
  - Transfer music from PC to device
  - Transfer videos from PC to device
  - Transfer photos from PC to device
  - Playlist management
  - Album artwork support

- **Application Management**
  - Install applications (APK for Android, IPA for iOS)
  - Uninstall applications
  - Export applications from device
  - View installed app list

- **File Operations**
  - Browse device file system
  - Copy files between PC and device
  - Create and delete directories
  - File compression and extraction

---

## Project Structure

```
dmy-mobile-transfer-app/
├── ChuanShuAgent/          # Android Agent Application
│   ├── src/
│   │   └── com/
│   │       ├── damy/
│   │       │   ├── android/
│   │       │   │   └── chuanshuagent/    # Main agent package
│   │       │   │       ├── common/       # Common utilities
│   │       │   │       ├── datamanager/  # Data management
│   │       │   │       ├── net/          # Network communication
│   │       │   │       ├── sysiface/     # System interfaces
│   │       │   │       └── ui/           # User interface
│   │       │   └── Utils/                # Utility classes
│   │       └── funambol/                 # Third-party libraries
│   ├── res/                   # Android resources
│   │   ├── drawable-*/        # Drawable resources
│   │   ├── layout/            # Layout files
│   │   ├── menu/              # Menu resources
│   │   ├── raw/               # Raw resources
│   │   └── values/            # Values (strings, styles)
│   └── AndroidManifest.xml    # Android manifest
│
├── MobileTools/             # PC Application (C++/MFC)
│   ├── MobileTools.sln       # Visual Studio solution
│   ├── ADBWrapper/           # ADB wrapper module
│   │   ├── ADBWrapper.cpp
│   │   ├── ADBWrapper.h
│   │   └── adb_api/          # ADB API files
│   ├── DriverInstaller/      # Driver installer module
│   ├── KDeviceWrapper/       # Device wrapper core module
│   │   ├── MobileDeviceWrapper.cpp   # Main device wrapper
│   │   ├── BackupManager.cpp         # Backup management
│   │   ├── RestoreManager.cpp        # Restore management
│   │   ├── CommonData.cpp            # Common data structures
│   │   ├── CommonFunctions.cpp       # Utility functions
│   │   ├── sqliteDB/                 # SQLite database support
│   │   ├── libplist/                 # Property list library
│   │   ├── libzip/                   # ZIP compression library
│   │   └── libcnary/                 # CNary library
│   ├── ExternalDlls/         # External DLL dependencies
│   └── Debug/                # Debug build output
│
└── Installer/              # Windows Installer Project
    ├── Installer.aip       # Advanced Installer project file
    └── Files/              # Installation files
        ├── MobileTools.exe
        ├── ChuanShuAgent.apk
        ├── ADBWrapper.dll
        ├── KDeviceWrapper.dll
        └── [other DLLs]

```

---

## Technology Stack

### PC Application (MobileTools)

| Component | Technology |
|-----------|------------|
| Language | C++ |
| Framework | MFC (Microsoft Foundation Classes) |
| Database | SQLite |
| Compression | zlib, libzip |
| Property List | libplist |
| Device Communication | iTunes MobileDevice.framework, ADB |
| Graphics | GDI+ |
| Build Tool | Visual Studio |
| Installer | Advanced Installer |

### Android Agent (ChuanShuAgent)

| Component | Technology |
|-----------|------------|
| Language | Java |
| Min SDK | Android API 11 (Honeycomb) |
| Target SDK | Android API 14+ |
| UI Framework | Android SDK |
| Networking | Java Socket (TCP) |
| Data Format | vCard (contacts) |

### Dependencies

#### PC Dependencies
- ADB (Android Debug Bridge)
- iTunes Mobile Device Support
- Microsoft Visual C++ 2010 Runtime
- GDI+ Libraries

#### Android Dependencies
- Android OS 3.0+
- No external dependencies (uses Android SDK only)

---

## Installation

### Pre-built Installer

1. Download `MobileSetup.exe` from the `Installer/Result/` directory
2. Run the installer
3. Follow the installation wizard
4. The installer will install:
   - MobileTools.exe (main application)
   - ChuanShuAgent.apk (Android agent)
   - Required DLLs
   - Device drivers

### System Requirements

| Requirement | Specification |
|-------------|---------------|
| OS | Windows XP/Vista/7/8/10 |
| RAM | 2 GB minimum |
| Disk Space | 500 MB minimum |
| Connection | USB 2.0 or higher |

---

## Usage Guide

### Getting Started

1. **Install the Application**
   - Run the installer and follow the prompts
   - Ensure device drivers are installed

2. **Connect Your Device**
   - Connect your mobile device via USB
   - Enable USB debugging on Android devices
   - For iOS devices, ensure iTunes is installed

3. **Install the Android Agent** (for Android devices)
   - The APK can be installed via the PC application
   - Or manually install `ChuanShuAgent.apk` on the device

### Basic Operations

#### Connecting a Device

1. Launch MobileTools.exe
2. Connect your device via USB
3. The application will automatically detect the device
4. Device information will be displayed

#### Backing Up Data

1. Select the data types to backup from the menu
2. Choose a backup location on your PC
3. Click "Start Backup"
4. Progress will be displayed in the status bar

#### Restoring Data

1. Select "Restore" from the menu
2. Choose the backup file to restore
3. Select data types to restore
4. Click "Start Restore"

#### Transferring Media

1. Connect your device
2. Navigate to the media type (Music/Video/Photos)
3. Select files to transfer
4. Use drag-and-drop or the transfer button

---

## Building from Source

### Prerequisites

- Visual Studio 2010 or later
- Android SDK
- Android NDK
- Advanced Installer (for installer project)

### Building the PC Application

1. Open `MobileTools/MobileTools.sln` in Visual Studio
2. Select the appropriate build configuration (Debug/Release)
3. Build the solution (Ctrl+Shift+B)
4. Output files will be in `MobileTools/Debug/` or `MobileTools/Release/`

### Building the Android Agent

1. Open Android Studio or Eclipse
2. Import the `ChuanShuAgent/` project
3. Build the project
4. Output APK will be in `ChuanShuAgent/bin/`

### Building the Installer

1. Open `Installer/Installer.aip` in Advanced Installer
2. Build the project
3. Output installer will be in `Installer/Result/`

---

## Architecture

### System Architecture

```
┌─────────────────────────────────────────────────────────┐
│                    MobileTools (PC)                     │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐   │
│  │    UI Layer  │  │  Data Layer  │  │ Device Layer │   │
│  │  (MFC/Win32) │  │   (SQLite)   │  │  (ADB/iTunes)│   │
│  └──────────────┘  └──────────────┘  └──────────────┘   │
└─────────────────────────────────────────────────────────┘
           │                         │
           │ TCP Socket              │ USB
           │                         │
    ┌──────▼──────┐          ┌───────▼────────┐
    │ ChuanShu    │          │   iOS Device   │
    │   Agent     │          │                │
    │ (Android)   │          │                │
    └─────────────┘          └────────────────┘
```

### Communication Protocol

The PC application communicates with the Android agent using a custom TCP socket protocol:

```
┌─────────────────────────────────────────────────────────┐
│  Packet Structure                                       │
├──────────────┬──────────────┬───────────────────────────┤
│ Packet Length│ Packet Type  │ Packet Data               │
│  (4 Bytes)   │ (4 Bytes)    │ (Variable)                │
└──────────────┴──────────────┴───────────────────────────┘
```

### Key Modules

| Module | Description |
|--------|-------------|
| MobileDeviceWrapper | Core device communication interface |
| BackupManager | Handles backup operations |
| RestoreManager | Handles restore operations |
| ADBWrapper | Android Debug Bridge wrapper |
| DriverInstaller | Device driver installation |

---

## Supported Data Types

| Data Type | Backup | Restore | Notes |
|-----------|--------|---------|-------|
| Contacts | ✓ | ✓ | vCard format |
| SMS/Messages | ✓ | ✓ | Full message history |
| Notes | ✓ | ✓ | Device notes |
| Calendar | ✓ | ✓ | Events and reminders |
| Call History | ✓ | ✓ | All call records |
| Music | ✓ | ✓ | iTunes DB format |
| Videos | ✓ | ✓ | Various formats |
| Photos | ✓ | ✓ | Original quality |
| Apps | ✓ | ✓ | APK/IPA packages |
| Voice Memos | ✓ | ✓ | Audio files |
| Camera Roll | ✓ | ✓ | Camera captures |

---

## License

This project is provided for educational and development purposes. 

---

## Contact

For issues and support, please refer to the project documentation or contact the development team.

---

## Appendix

### Device Property Keys

| Key | Description |
|-----|-------------|
| DeviceName | Device display name |
| DeviceClass | Device type (iPhone, iPad, Android) |
| ModelNumber | Hardware model number |
| ProductType | Product identifier |
| SerialNumber | Device serial number |
| UniqueDeviceID | Device UUID |
| FirmwareVersion | iOS/Android version |
| WiFiAddress | MAC address |

### Error Codes

| Code | Description |
|------|-------------|
| 0 | Success |
| -1 | Device not connected |
| -2 | Operation failed |
| -3 | Insufficient storage |
| -4 | Invalid data format |
| -5 | Permission denied |


