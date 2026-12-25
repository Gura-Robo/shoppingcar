# Shopping_GUI — 智能导购机器人 Qt 上位机

**中文** | [English](README_EN.md)

面向智能导购机器人触控终端的 **Qt 5（C++）** 上位机交互软件，部署于 **NVIDIA Jetson Nano**（外接电容式触控屏，`MainWindow` 默认最大化自适应，兼容触控与鼠标），提供**跟随表情互动、多点位导航指令下发、自助扫码/AI 识别结算**三大功能模块，并通过物理串口 `QSerialPort` 与整机其他异构算力板端协同通信。

![C++](https://img.shields.io/badge/C%2B%2B-11%2B-00599C?logo=cplusplus&logoColor=white)
![Qt](https://img.shields.io/badge/Qt-5.9.5-41CD52?logo=qt&logoColor=white)
![Build](https://img.shields.io/badge/Build-qmake%203.1-41CD52)
![Platform](https://img.shields.io/badge/Platform-Jetson%20Nano%20(aarch64)-76B900?logo=nvidia&logoColor=white)
![Protocol](https://img.shields.io/badge/Serial-QSerialPort%20115200%208N1-blue)

> **架构与仓库边界说明**：整机采用多板异构解耦架构——**NVIDIA Jetson Nano**（`aarch64-linux-gnu` / Ubuntu，默认串口 `/dev/ttyTHS1`）负责 Qt 上位机人机交互，经物理串口对接 **RK3588（导航建图与视觉推理端）** 及 **ESP32（micro-ROS 底盘控制端）**。本仓库仅包含 Jetson Nano 端的 Qt GUI 与串口通信模块，不包含 RK3588 侧的导航/YOLO/扫码推理代码与 ESP32 侧的底盘控制固件。

---

## 1. 效果演示（Demo）

![实机联调演示](demo_showcase.jpeg)

上位机运行于 **NVIDIA Jetson Nano** 外接电容式触控屏上，启动后主界面默认最大化自适应显示，支持触控手势与鼠标点击双输入：
- **模式调度联动**：在主界面切换「跟随模式」或「导航模式」并选择目标区域（生活用品 / 食品区 / 服装区），通过 `/dev/ttyTHS1` 实时向外部控制链路下发 8 字节二进制控制帧，协同 RK3588 与 ESP32（micro-ROS）完成整机运动状态切换。
- **表情互动与自助结算**：跟随页支持触控/点击触发 `winking.gif` → `poke.gif` 动图反馈；结算页下发扫码/AI 识别文本指令，接收 RK3588 视觉端回传的商品标识并实时汇总金额、弹出付款码（6 秒后自动返回主界面）。

---

## 2. 核心工程亮点

1. **多板异构解耦 + 单例式 `SerialManager` 信号槽路由**
   - 算力层面将交互显示（Jetson Nano）、导航与视觉推理（RK3588）、底层运动控制（ESP32 / micro-ROS）按板级物理隔离，降低单板负载与模块耦合。
   - 软件层面由 `MainWindow` 统一持有唯一 `SerialManager` 实例作为全局信号路由中心；各业务子窗口（`Follow` / `Navigation` / `Checkout`）不直接依赖 `QSerialPort`，仅通过 Qt 信号（`chooseMode`、`QuitFollow`、`ChoosePosition`、`QuitNavigation`、`SendCommand`）和槽（`onScannerCode`）与通信层交互。
   - 子窗口采用 `QPointer` 守卫的懒加载创建机制，避免重复实例化及悬空指针风险。

2. **异步非阻塞串口 IO 与流式粘包/半包处理**
   - `SerialManager` 未采用阻塞式 `waitForReadyRead()` / `waitForBytesWritten()`，而是依托 Qt 事件循环与 `QSerialPort::readyRead` 信号触发回调 `onReadyRead()`，保证 UI 渲染、动图播放与触控响应不被串口等待阻塞。
   - 内部维护 `m_rxbuffer` 字节缓冲，每次回调仅做追加，通过 `while ((idx = m_rxbuffer.indexOf('\n')) != -1)` 循环截取完整行帧，处理串口常见粘包与半包问题。
   - *(注：当前工程未引入 `QThread` / `moveToThread` / `QtConcurrent`，UI 与串口 IO 均运行在主线程事件循环中。)*

3. **双格式串口通信协议封装（二进制控制帧 + UTF-8 行协议）**
   - 串口固定配置为 **`115200 8N1`、无流控**（默认设备 `/dev/ttyTHS1`），同一通道兼容两类轻量协议：

| 方向 | 类别 | 格式定义 | 触发入口 / 用途 |
| :---: | :--- | :--- | :--- |
| TX | 二进制控制帧（8 B 定长） | `0xAA` \| `modeFollow` \| `modeNav` \| `ChoosePosition` \| `0x00` \| `0x00` \| `0x0D` \| `0x0A` | `onSendModeFrame()` / `onSendPositionFrame()`：启停跟随与导航、下发点位（`1`=生活用品、`2`=食品区、`3`=服装区、`0`=清除） |
| TX | UTF-8 文本命令帧 | `<Command>\n`（无帧头/无校验） | `onSendCommandFrame()`：发送 `StartCoderScan\n`、`StartYoloScan\n`、`StopScan\n` |
| RX | UTF-8 文本结果帧 | `<SKU>\n`（按 `\n` 分帧并 `trimmed()`） | `onReadyRead()` → `dataReceived(text)` → `Checkout::onScannerCode()` |

4. **触控动图状态机与自动计价结算链路**
   - `Follow` 页面为 `gifLabel` 开启 `Qt::WA_AcceptTouchEvents` 并安装 `eventFilter`，统一兼容电容触控（`QEvent::TouchBegin`）与鼠标点击（`QEvent::MouseButtonPress`）；通过 `inPokeCycle` 状态位与 `QMovie::frameChanged` 精确控制 `winking.gif` → `poke.gif`（播完一轮至 `frameCount() - 1`）→ `winking.gif` 的完整播放闭环。
   - `Checkout` 页面维护 3 列 `QTableWidget`（条码 / 名称 / 价格），目前硬编码映射 7 类商品 SKU（`Cola`、`Cleanser`、`ExplosiveSalt`、`OvenRoll`、`RedBull`、`Battery`、`Fruit`），通过 `QRegExp("[^0-9\\.]+")` 提取金额并实时汇总（保留 2 位小数）；点击付款后使用 `QSplashScreen` 等比缩放展示 `paycode.png`，通过非阻塞 `QTimer::singleShot(6000, ...)` 在 6 秒后自动关闭并返回主界面。

5. **基础异常检测（含已知改进项）**
   - 已实现：串口打开失败检测、运行时 `QSerialPort::errorOccurred`（过滤 `NoError`）信号转发、发送前 `isOpen()` 校验、`write()` 返回字节数完整性校验、析构自动 `close()`。
   - 已知局限（后续迭代重点）：错误信号当前仅通过 `qWarning()` 输出至终端，尚未接入 UI 弹窗/状态栏；二进制与文本帧均未带 CRC 校验与重传/心跳重连；`m_txbuffer` 为复用模板，退出导航时第一帧可能携带旧点位字节。

---

## 3. 系统架构与数据流

```mermaid
flowchart LR
    subgraph JN["NVIDIA Jetson Nano（Qt 上位机 / 主线程事件循环 a.exec()）"]
        MAIN["MainWindow<br/>主菜单 & 信号路由中心<br/>最大化自适应 / 触控与鼠标"]
        FOLLOW["Follow<br/>winking/poke GIF<br/>eventFilter 触控交互"]
        NAV["Navigation<br/>点位选择: 1/2/3<br/>退出清零: 0"]
        CHECK["Checkout<br/>识别指令 / SKU 映射<br/>QTableWidget & 总价<br/>QSplashScreen 付款码"]
        SM["SerialManager<br/>QSerialPort (/dev/ttyTHS1)<br/>115200 8N1<br/>m_txbuffer (8B) / m_rxbuffer"]
    end

    subgraph EXT["外部异构板端（不在本仓库内）"]
        RK["RK3588<br/>导航建图与视觉推理端"]
        ESP["ESP32<br/>micro-ROS 底盘控制端"]
    end

    MAIN -- "懒加载 & hide/show" --> FOLLOW
    MAIN -- "懒加载 & hide/show" --> NAV
    MAIN -- "懒加载 & hide/show" --> CHECK

    MAIN -- "chooseMode(follow, nav)" --> SM
    FOLLOW -- "QuitFollow(0, 0)" --> SM
    NAV -- "ChoosePosition(0/1/2/3)<br/>QuitNavigation(0, 0)" --> SM
    CHECK -- "SendCommand(Start*/StopScan)" --> SM
    SM -- "dataReceived(QString)" --> CHECK
    SM -. "errorOccurred → qWarning()" .-> MAIN

    SM -- "TX: 8B 控制帧 / UTF-8 命令\\n" --> RK
    RK -- "RX: 商品标识 SKU\\n" --> SM
    RK -. "导航/运动指令联动" .-> ESP
    SM -. "物理串口协议交互" .-> ESP
```

---

## 4. 目录结构

```text
Qtproject/
├── README.md                          # 中文说明文档
├── README_EN.md                       # 英文说明文档
├── demo_showcase.jpeg                 # 实机联调演示图
├── Shopping_GUI/                      # Qt 上位机源码目录（当前含编译产物）
│   ├── Shopping_GUI.pro               # qmake 工程文件（core gui serialport widgets）
│   ├── resources.qrc                  # 资源清单（jpg / png / gif）
│   ├── main.cpp                       # 程序入口（QApplication + MainWindow 最大化启动）
│   ├── mainwindow.{h,cpp,ui}          # 主界面、子窗口懒加载与信号槽路由
│   ├── serialmanager.{h,cpp}          # QSerialPort 异步收发、组帧与换行分包封装
│   ├── follow.{h,cpp,ui}              # 跟随模式页面与触摸/点击 GIF 切换状态机
│   ├── navigation.{h,cpp,ui}          # 导航模式页面（生活用品 / 食品区 / 服装区）
│   ├── checkout.{h,cpp,ui}            # 结算页面（指令下发、SKU 查表、自动计价、付款码）
│   ├── download.jpg / paycode.png     # 静态图片资源
│   └── winking.gif / poke.gif         # 跟随模式表情动图资源
└── build-Shopping_GUI-unknown-Debug/  # Qt Creator 生成的 Debug 影子构建目录
```

---

## 5. 快速开始（Quick Start）

### 环境依赖
基于仓库中 [Shopping_GUI/Makefile](Shopping_GUI/Makefile) 与 [Shopping_GUI/Shopping_GUI.pro](Shopping_GUI/Shopping_GUI.pro) 的真实依赖：
- **硬件与系统**：NVIDIA Jetson Nano（`aarch64-linux-gnu` / Ubuntu，外接电容式触控屏；亦可在 x86_64 Linux 上用对应 Qt 5 工具链重新编译）
- **编译工具链**：`g++`、`make`、`qmake`（既有构建版本：`qmake 3.1 / Qt 5.9.5`）
- **Qt 模块**：`Qt5Core`、`Qt5Gui`、`Qt5Widgets`、`Qt5SerialPort`（链接依赖含 `-lGLESv2 -lpthread`）

在 Ubuntu / Debian 系系统安装开发包：
```bash
sudo apt-get update
sudo apt-get install -y build-essential qt5-qmake qtbase5-dev libqt5serialport5-dev
```

### 影子构建（Release，推荐，避免污染源码目录）
```bash
# 在项目根目录 Qtproject/ 下执行
mkdir -p build-release && cd build-release
/usr/lib/qt5/bin/qmake -o Makefile ../Shopping_GUI/Shopping_GUI.pro
make -j$(nproc)
```

> 若需生成 Debug 版本（对应已有 `build-Shopping_GUI-unknown-Debug/` 的配置）：
> ```bash
> /usr/lib/qt5/bin/qmake -o Makefile ../Shopping_GUI/Shopping_GUI.pro -spec linux-g++ CONFIG+=debug CONFIG+=qml_debug
> make -j$(nproc)
> ```

### 运行
```bash
# 确保 Jetson Nano 串口节点存在且当前用户有读写权限（默认 /dev/ttyTHS1）
./Shopping_GUI
```

若调试环境使用其他串口节点（例如 `/dev/ttyS0`、`/dev/ttyUSB0`），需修改 [Shopping_GUI/serialmanager.cpp](Shopping_GUI/serialmanager.cpp#L10) 中的 `m_serial->setPortName("/dev/ttyTHS1");` 后重新编译。

---

## 6. 常见问题与排错指南（Troubleshooting）

### Q1：启动后终端打印 `打开串口失败：Permission denied` 或 `No such file or directory`
- **原因**：`serialmanager.cpp` 默认使用 Jetson Nano 的 UART 设备 `/dev/ttyTHS1`；普通用户默认无串口设备读写权限，或在非 Jetson 平台上设备名不同。
- **排查与解决**：
  ```bash
  # 1. 查看实际可用的串口设备节点及所属用户组
  ls -l /dev/ttyTHS* /dev/ttyS* /dev/ttyUSB* /dev/ttyACM* 2>/dev/null

  # 2. 将当前用户加入 dialout 组（重新登录后生效）
  sudo usermod -aG dialout $USER

  # 3. 临时调试时可直接确认权限（以 ttyTHS1 为例）
  sudo chmod 666 /dev/ttyTHS1
  ```
  若板端不是 `/dev/ttyTHS1`，请修改 `Shopping_GUI/serialmanager.cpp` 第 10 行并重新执行 `qmake && make`。

### Q2：编译报错 `Unknown module(s) in QT: serialport` 或混入跨平台 `.o` 文件导致链接失败
- **原因**：缺少 `libqt5serialport5-dev`；或者源码目录 `Shopping_GUI/` 中残留了 Jetson Nano（`aarch64-linux-gnu`）生成的 `Makefile`、`moc_*.cpp`、`ui_*.h` 与 `.o` 文件。
- **解决**：
  ```bash
  # 安装 Qt5 SerialPort 开发包
  sudo apt-get install -y libqt5serialport5-dev

  # 若更换架构/Qt 版本编译，务必在独立构建目录清理后重建
  # （注意：执行前确认不需要保留仓库内预编译的 Shopping_GUI 二进制）
  cd Shopping_GUI && make distclean
  cd .. && mkdir -p build-release && cd build-release
  qmake ../Shopping_GUI/Shopping_GUI.pro && make -j$(nproc)
  ```

### Q3：界面点击按钮无反应、串口通信异常但屏幕没有任何弹窗提示
- **原因与排查**：
  1. `MainWindow` 仅通过 `qWarning()` 打印 `SerialManager::errorOccurred`，全屏运行时需在启动终端查看日志（如 `[SerialManager] 串口错误：...` / `写入字节` / `模板内容`）。
  2. `Checkout::onScannerCode()` 仅匹配 7 个固定英文 SKU（大小写敏感），若 RK3588 视觉端发来的字符串不匹配或**未以 `\n` 结尾**，界面会静默忽略。
  3. 退导航时 `Navigation::onQuitNavigation()` 会连续发送两帧（`QuitNavigation(0, 0)` 与 `ChoosePosition(0)`）；因 `m_txbuffer` 为复用数组，第一帧的 Byte 3 仍保留旧点位值，联调协议解析时需注意以完整清零帧为准或对 `m_txbuffer` 做发送前复位。
  4. 可用 `picocom` 或 `pyserial` 回环验证 Jetson Nano 串口收发链路：
     ```bash
     # 确认串口参数 115200 8N1 能否正常通信
     picocom -b 115200 /dev/ttyTHS1
     ```
