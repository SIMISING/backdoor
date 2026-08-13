# Nyang C2 Framework

A lightweight, cross-platform Command and Control (C2) proof-of-concept framework written in C++ for security research, testing, and educational purposes.

> ⚠️ **Disclaimer & Notice**: This project is experimental, incomplete, and contains known architectural limitations and security flaws. It is intended strictly for academic research, educational demonstrations, and authorized testing in controlled laboratory environments. Unauthorized use against targets without prior consent is strictly illegal.

---

## Features
- **Interactive Console & UI**: Multi-session management with session database persistence (`nyang_sessions.db`).
- **Cross-Platform Support**: Server and agent architecture targeting both Linux and Windows environments.
- **Encrypted Communication**: Secure socket transport utilizing AES-256-CBC encryption with fallback options.
- **Payload Builder**: Integrated build command to automatically compile configured Windows (`.exe`) or Linux (`.elf`) agents on the fly.
- **Remote Operations**:
  - Interactive shell command execution
  - Detailed system information harvesting
  - Bidirectional file upload and download
  - Screen capture / screenshot retrieval
  - Keylogging capabilities (supporting X11, Linux input event interfaces, and Windows API)
  - Persistence installation (Windows Registry & Linux Crontab)
  - Remote DLL injection & self-deletion mechanics (Windows)

---

## Requirements
- **Compiler**: `g++` (C++17 or higher)
- **Cross-Compiler** (Optional, for Windows agent generation): `x86_64-w64-mingw32-g++`
- **Build Tool**: `make`
- **Libraries**: OpenSSL (for AES-256 encryption)
- **Utilities** (for Linux screen capture): `grim`, `imagemagick`, or `x11-apps`

---

## Building the Project

### 1. Clean previous build artifacts
```bash
cd /home/hello/Desktop/nyang
make clean
```

### 2. Compile Server and Agent
```bash
make
```

---

## Usage

### 1. Start the C2 Server
Launch the C2 listening server by passing the desired port number:
```bash
cd /home/hello/Desktop/nyang
./c2_server 8080
```

### 2. Connect a Local Agent (Testing)
Run the agent binary directly specifying the listener IP and port:
```bash
cd /home/hello/Desktop/nyang
./c2_agent 127.0.0.1 8080
```

### 3. Generate Custom Agent Payloads
Inside the `nyang_c2>` interactive server shell, use the built-in `build` command to compile tailored binaries:

- **Generate a Windows executable agent:**
  ```bash
  build -p cpp/reverse_tcp LHOST=127.0.0.1 LPORT=8080 -f exe > agent.exe
  ```

- **Generate a Linux ELF binary agent:**
  ```bash
  build -p cpp/reverse_tcp LHOST=127.0.0.1 LPORT=8080 -f elf > agent
  ```

---

## Known Limitations & Flaws
- **Work in Progress**: This project is not a completed production tool and is subject to unexpected behavior or crashes during active network interruptions.
- **Basic Encryption Setup**: Default static key definitions are embedded within source headers and should be modified prior to testing.
- **Display Server Dependencies**: Keylogging and screenshot capture on Linux depend heavily on system display environments (X11 vs. Wayland) and permission levels (`/dev/input` access).
- **Hardcoded Fallbacks**: Network connection retry delays and time-out intervals are hardcoded in the current implementation.

---

## License
Provided "as-is" for educational and research purposes only.