# Shopping_GUI — Smart Shopping Robot Qt HMI

[中文](README.md) | **English**

A **Qt 5 (C++)** touchscreen human-machine interface (HMI) for a smart shopping robot, deployed on an **NVIDIA Jetson Nano** with an external capacitive touchscreen (`MainWindow` launches maximized with adaptive layout, supporting both touch and mouse input). It integrates **interactive follow-mode animations, multi-waypoint navigation dispatch, and self-checkout (barcode/AI recognition & billing)**, communicating with heterogeneous companion boards over physical UART via `QSerialPort`.

![C++](https://img.shields.io/badge/C%2B%2B-11%2B-00599C?logo=cplusplus&logoColor=white)
![Qt](https://img.shields.io/badge/Qt-5.9.5-41CD52?logo=qt&logoColor=white)
![Build](https://img.shields.io/badge/Build-qmake%203.1-41CD52)
![Platform](https://img.shields.io/badge/Platform-Jetson%20Nano%20(aarch64)-76B900?logo=nvidia&logoColor=white)
![Protocol](https://img.shields.io/badge/Serial-QSerialPort%20115200%208N1-blue)

> **Architecture & Repository Scope**: The complete robot uses a multi-board heterogeneous decoupled architecture—**NVIDIA Jetson Nano** (`aarch64-linux-gnu` / Ubuntu, default UART `/dev/ttyTHS1`) handles the Qt touchscreen HMI and communicates over physical serial with an **RK3588** (navigation/mapping and vision inference) and an **ESP32** (micro-ROS chassis control). This repository contains only the Jetson Nano Qt GUI and serial communication layer; RK3588 navigation/YOLO/barcode inference code and ESP32 chassis firmware are maintained separately.

---

## 1. Demo

![Hardware Integration Demo](demo_showcase.jpeg)

The HMI runs on an **NVIDIA Jetson Nano** connected to a capacitive touchscreen, launching maximized with adaptive sizing and dual touch/mouse support:
- **Mode Dispatch Integration**: Switching between Follow and Navigation modes and selecting target zones (Household / Food / Apparel) transmits fixed 8-byte binary control frames over `/dev/ttyTHS1` to coordinate whole-robot state transitions across the RK3588 and ESP32 (micro-ROS).
- **Interactive Follow & Self-Checkout**: The follow screen triggers `winking.gif` -> `poke.gif` playback feedback on touch or click; the checkout screen dispatches barcode/AI scan commands, receives recognized SKU strings from the RK3588 vision endpoint, updates the running total in real time, and displays the payment QR code for 6 seconds before automatically returning home.

---

## 2. Key Engineering Highlights

1. **Multi-Board Decoupling + Singleton `SerialManager` Signal Routing**
   - Compute workloads are physically isolated across boards: HMI rendering on **Jetson Nano**, SLAM/navigation and vision inference on **RK3588**, and low-level chassis control on **ESP32 (micro-ROS)**.
   - In software, `MainWindow` owns the single `SerialManager` instance and acts as the central signal router. Child views (`Follow`, `Navigation`, `Checkout`) hold no direct reference to `QSerialPort`; they communicate solely via Qt signals (`chooseMode`, `QuitFollow`, `ChoosePosition`, `QuitNavigation`, `SendCommand`) and slots (`onScannerCode`).
   - Child windows are lazily instantiated and guarded by `QPointer` to prevent duplicate creation and dangling pointers.

2. **Asynchronous Non-Blocking Serial I/O & Stream Framing**
   - `SerialManager` avoids blocking calls (`waitForReadyRead()` / `waitForBytesWritten()`), relying on Qt's event loop and `QSerialPort::readyRead` -> `onReadyRead()` to keep UI rendering, GIF playback, and touch input responsive.
   - Incoming bytes are appended to `m_rxbuffer`, and complete lines are extracted in a `while ((idx = m_rxbuffer.indexOf('\n')) != -1)` loop to handle partial and coalesced serial packets (fragmentation / sticky packets).
   - *(Note: The current codebase does not use `QThread`, `moveToThread`, or `QtConcurrent`; both UI rendering and serial I/O run on the main thread's event loop.)*

3. **Dual-Format Serial Protocol (Binary Control Frame + UTF-8 Lines)**
   - Configured at **`115200 8N1`, no flow control** on `/dev/ttyTHS1`, multiplexing two lightweight message formats on the same UART:

| Dir | Type | Frame Format | Trigger / Purpose |
| :---: | :--- | :--- | :--- |
| TX | Binary control frame (fixed 8 B) | `0xAA` \| `modeFollow` \| `modeNav` \| `ChoosePosition` \| `0x00` \| `0x00` \| `0x0D` \| `0x0A` | `onSendModeFrame()` / `onSendPositionFrame()`: toggle follow/nav modes and send waypoint ID (`1`=Household, `2`=Food, `3`=Apparel, `0`=Clear) |
| TX | UTF-8 command line | `<Command>\n` (no header / checksum) | `onSendCommandFrame()`: sends `StartCoderScan\n`, `StartYoloScan\n`, `StopScan\n` |
| RX | UTF-8 result line | `<SKU>\n` (split on `\n`, `trimmed()`) | `onReadyRead()` -> `dataReceived(text)` -> `Checkout::onScannerCode()` |

4. **Touch-Driven Animation State Machine & Auto-Billing Pipeline**
   - `Follow` enables `Qt::WA_AcceptTouchEvents` on `gifLabel` and installs an `eventFilter` handling both `QEvent::TouchBegin` and `QEvent::MouseButtonPress`. Together with `inPokeCycle` and `QMovie::frameChanged`, it transitions cleanly from `winking.gif` -> one full cycle of `poke.gif` (up to `frameCount() - 1`) -> back to `winking.gif`.
   - `Checkout` maintains a 3-column `QTableWidget` (Code / Name / Price) mapping 7 hardcoded SKU keys (`Cola`, `Cleanser`, `ExplosiveSalt`, `OvenRoll`, `RedBull`, `Battery`, `Fruit`) to display names and prices. Totals are parsed via `QRegExp("[^0-9\\.]+")` and formatted to 2 decimal places. Confirming payment displays a scaled `paycode.png` via `QSplashScreen`, then automatically dismisses back to home using a non-blocking `QTimer::singleShot(6000, ...)`.

5. **Baseline Error Handling (& Known Gaps)**
   - Implemented: port open failure check, runtime `QSerialPort::errorOccurred` forwarding (filtering out `NoError`), pre-send `isOpen()` guard, `write()` byte-count verification, and `close()` on destruction.
   - Known gaps for future hardening: errors are currently logged only via `qWarning()` (not surfaced in a dialog or status bar); frames lack CRC checksums, ACKs, heartbeats, and auto-reconnect; `m_txbuffer` is a stateful shared buffer, so exiting navigation may send the previous waypoint byte in the first frame before clearing it.

---

## 3. Architecture & Data Flow

```mermaid
flowchart LR
    subgraph JN["NVIDIA Jetson Nano (Qt HMI / Main Thread: a.exec())"]
        MAIN["MainWindow<br/>Home Menu & Signal Router<br/>Maximized Adaptive / Touch & Mouse"]
        FOLLOW["Follow<br/>winking/poke GIF<br/>eventFilter Touch Input"]
        NAV["Navigation<br/>Waypoints: 1/2/3<br/>Reset on Exit: 0"]
        CHECK["Checkout<br/>Scan Cmds / SKU Map<br/>QTableWidget & Total<br/>QSplashScreen Pay QR"]
        SM["SerialManager<br/>QSerialPort (/dev/ttyTHS1)<br/>115200 8N1<br/>m_txbuffer (8B) / m_rxbuffer"]
    end

    subgraph EXT["External Heterogeneous Boards (Outside this repo)"]
        RK["RK3588<br/>SLAM, Navigation & Vision Inference"]
        ESP["ESP32<br/>micro-ROS Chassis Control"]
    end

    MAIN -- "Lazy init & hide/show" --> FOLLOW
    MAIN -- "Lazy init & hide/show" --> NAV
    MAIN -- "Lazy init & hide/show" --> CHECK

    MAIN -- "chooseMode(follow, nav)" --> SM
    FOLLOW -- "QuitFollow(0, 0)" --> SM
    NAV -- "ChoosePosition(0/1/2/3)<br/>QuitNavigation(0, 0)" --> SM
    CHECK -- "SendCommand(Start*/StopScan)" --> SM
    SM -- "dataReceived(QString)" --> CHECK
    SM -. "errorOccurred -> qWarning()" .-> MAIN

    SM -- "TX: 8B Frame / UTF-8 Cmd\\n" --> RK
    RK -- "RX: Recognized SKU\\n" --> SM
    RK -. "Navigation / motion link" .-> ESP
    SM -. "Physical UART protocol" .-> ESP
```

---

## 4. Directory Structure

```text
Qtproject/
├── README.md                          # Chinese documentation
├── README_EN.md                       # English documentation
├── demo_showcase.jpeg                 # Hardware integration demo image
├── Shopping_GUI/                      # Qt HMI source directory (includes build artifacts)
│   ├── Shopping_GUI.pro               # qmake project file (core gui serialport widgets)
│   ├── resources.qrc                  # Embedded resource manifest (jpg / png / gif)
│   ├── main.cpp                       # Entry point (QApplication + maximized MainWindow)
│   ├── mainwindow.{h,cpp,ui}          # Home view, lazy child creation, signal routing
│   ├── serialmanager.{h,cpp}          # QSerialPort async I/O, framing, newline parsing
│   ├── follow.{h,cpp,ui}              # Follow view & touch/click GIF state machine
│   ├── navigation.{h,cpp,ui}          # Navigation view (Household / Food / Apparel)
│   ├── checkout.{h,cpp,ui}            # Checkout view (scan cmds, SKU map, billing, QR)
│   ├── download.jpg / paycode.png     # Static image assets
│   └── winking.gif / poke.gif         # Follow-mode GIF animation assets
└── build-Shopping_GUI-unknown-Debug/  # Qt Creator Debug shadow build directory
```

---

## 5. Quick Start

### Dependencies
Derived directly from [Shopping_GUI/Makefile](Shopping_GUI/Makefile) and [Shopping_GUI/Shopping_GUI.pro](Shopping_GUI/Shopping_GUI.pro):
- **Hardware & OS**: NVIDIA Jetson Nano (`aarch64-linux-gnu` / Ubuntu) with capacitive touchscreen (also rebuildable on x86_64 Linux with a matching Qt 5 toolchain)
- **Toolchain**: `g++`, `make`, `qmake` (existing build uses `qmake 3.1 / Qt 5.9.5`)
- **Qt Modules**: `Qt5Core`, `Qt5Gui`, `Qt5Widgets`, `Qt5SerialPort` (linked with `-lGLESv2 -lpthread`)

Install development packages on Ubuntu / Debian:
```bash
sudo apt-get update
sudo apt-get install -y build-essential qt5-qmake qtbase5-dev libqt5serialport5-dev
```

### Shadow Build (Release, Recommended)
```bash
# Run from project root Qtproject/
mkdir -p build-release && cd build-release
/usr/lib/qt5/bin/qmake -o Makefile ../Shopping_GUI/Shopping_GUI.pro
make -j$(nproc)
```

> For a Debug build (matching `build-Shopping_GUI-unknown-Debug/`):
> ```bash
> /usr/lib/qt5/bin/qmake -o Makefile ../Shopping_GUI/Shopping_GUI.pro -spec linux-g++ CONFIG+=debug CONFIG+=qml_debug
> make -j$(nproc)
> ```

### Run
```bash
# Ensure the Jetson Nano serial node exists and is readable/writable (default: /dev/ttyTHS1)
./Shopping_GUI
```

If your environment exposes a different serial device (e.g., `/dev/ttyS0` or `/dev/ttyUSB0`), update `m_serial->setPortName("/dev/ttyTHS1");` in [Shopping_GUI/serialmanager.cpp](Shopping_GUI/serialmanager.cpp#L10) and rebuild.

---

## 6. Troubleshooting

### Q1: Startup logs `Permission denied` or `No such file or directory` on the serial port
- **Cause**: `serialmanager.cpp` defaults to the Jetson Nano UART device `/dev/ttyTHS1`. Your user may lack serial permissions, or a non-Jetson platform may expose a different UART node name.
- **Fix**:
  ```bash
  # 1. Inspect available serial devices and group ownership
  ls -l /dev/ttyTHS* /dev/ttyS* /dev/ttyUSB* /dev/ttyACM* 2>/dev/null

  # 2. Add your user to the dialout group (re-login required)
  sudo usermod -aG dialout $USER

  # 3. Quick temporary check (replace with your actual node)
  sudo chmod 666 /dev/ttyTHS1
  ```
  If the port name differs, update line 10 of `Shopping_GUI/serialmanager.cpp` and re-run `qmake && make`.

### Q2: Build fails with `Unknown module(s) in QT: serialport` or cross-arch link errors
- **Cause**: Missing `libqt5serialport5-dev`, or leftover `Makefile`, `moc_*.cpp`, `ui_*.h`, and `.o` files built for Jetson Nano (`aarch64-linux-gnu`) inside `Shopping_GUI/`.
- **Fix**:
  ```bash
  # Install Qt5 SerialPort dev headers
  sudo apt-get install -y libqt5serialport5-dev

  # Clean stale in-source artifacts before switching architecture/Qt kits
  # (Back up the prebuilt Shopping_GUI binary first if you need to keep it)
  cd Shopping_GUI && make distclean
  cd .. && mkdir -p build-release && cd build-release
  qmake ../Shopping_GUI/Shopping_GUI.pro && make -j$(nproc)
  ```

### Q3: Buttons appear unresponsive or serial fails silently with no UI alert
- **Checks**:
  1. `MainWindow` only logs `SerialManager::errorOccurred` via `qWarning()`. In fullscreen mode, check terminal output for `[SerialManager]` logs (errors, byte counts, hex frames).
  2. `Checkout::onScannerCode()` only matches 7 case-sensitive SKU strings and requires a trailing `\n`; unrecognized or unterminated payloads from the RK3588 vision endpoint are silently ignored.
  3. On exit, `Navigation::onQuitNavigation()` emits two consecutive signals (`QuitNavigation(0, 0)` then `ChoosePosition(0)`). Because `m_txbuffer` is reused, Byte 3 in the first frame still holds the previous waypoint ID until the second frame clears it.
  4. Sanity-check the Jetson Nano serial link with `picocom` or `pyserial` at `115200 8N1`:
     ```bash
     picocom -b 115200 /dev/ttyTHS1
     ```
