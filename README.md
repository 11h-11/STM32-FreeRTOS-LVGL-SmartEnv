# STM32 FreeRTOS + LVGL 智能环境监测与预警终端

<p align="left">
  <img src="https://img.shields.io/badge/MCU-STM32F103ZET6%20(72MHz)-0366d6?style=flat-square" alt="MCU">
  <img src="https://img.shields.io/badge/RTOS-FreeRTOS%20(7%20Tasks%20%2B%20IPC)-2ea44f?style=flat-square" alt="RTOS">
  <img src="https://img.shields.io/badge/GUI-LVGL%20v7.11%20%2B%20GUI%20Guider-8957e5?style=flat-square" alt="LVGL">
  <img src="https://img.shields.io/badge/Cloud-OneNET%20MQTT%20(Paho)%20%2B%20SoftAP-orange?style=flat-square" alt="MQTT">
  <img src="https://img.shields.io/badge/Voice-SU--03T%20Offline%20Voice-informational?style=flat-square" alt="SU03T">
  <img src="https://img.shields.io/badge/License-MIT-green?style=flat-square" alt="License">
</p>

基于 **STM32F103ZET6**、**FreeRTOS**、**LVGL v7.11（NXP GUI Guider 设计）**、**ESP8266 + OneNET MQTT** 与 **SU-03T 离线语音模块** 构建的多传感器智能环境监测与预警终端。系统完整打通 **多源传感器感知（温湿度/烟雾/光照/VOC/甲醛/CO2）→ FreeRTOS 多任务调度与 IPC 异步解耦 → FSMC 320×240 本地大屏实时可视化 → 声光/夜灯自动联动告警 → SU-03T 离线语音双向播报 → ESP8266 SoftAP 免烧录配网与 OneNET 云端双向控制** 全链路。

---

## 目录

- [实机运行与界面展示](#实机运行与界面展示)
- [系统整体架构](#系统整体架构)
- [核心技术亮点](#核心技术亮点)
- [FreeRTOS 多任务与 IPC 调度设计](#freertos-多任务与-ipc-调度设计)
- [硬件外设与引脚映射](#硬件外设与引脚映射)
- [联网状态机与云端通信协议](#联网状态机与云端通信协议)
- [离线语音交互协议](#离线语音交互协议)
- [仓库目录结构与编译说明](#仓库目录结构与编译说明)
- [安全配置说明](#安全配置说明)
- [关联开源项目](#关联开源项目)

---

## 实机运行与界面展示

### 1. NXP GUI Guider 界面设计（`SmartHome_UI`）

<p align="center">
  <img src="docs/images/01_gui_guider_ui_design.png" width="760" alt="NXP GUI Guider SmartHome_UI 界面设计">
</p>

- **设计看点**：基于 NXP GUI Guider 构建 `320×240` 横屏主视图 `screen`，顶部状态栏（`cont_1`）呈现日期时间与 Wi-Fi 连接状态；中部四卡片分别承载 **温湿度**、**烟雾值及动态进度条**、**BH1750 / 光敏 ADC 双路光照** 与 **系统运行时长 + 天气预报**；底部配置 `灯光`（`switch_light1`）与 `夜灯`（`switch_nightlight`）开关，与硬件端及 OneNET 云端状态双向同步。

### 2. STM32 硬件台架与 LVGL 真机运行实拍

<p align="center">
  <img src="docs/images/02_hardware_demo_running.jpg" width="520" alt="STM32F103ZET6 硬件台架与 LVGL 真机运行实拍">
</p>

- **实测看点**：STM32F103ZET6 开发板通过 FSMC 16 位并口实机渲染 `320×240` LVGL 界面，顶部显示 `WiFi: 已连接` 与实时时钟，现场读取温湿度 **`26.7 °C / 49 %`**、烟雾数值 **`191`**、光敏辅助 **`ADC 3694`**；在 **`0.0 lx`** 低光照（`< 20.0 lx`）条件下自动触发左侧蓝色夜灯 LED 联动点亮。台架同步可见板载 **ESP8266** Wi-Fi 模组、**MQ-2 烟雾传感器**、**继电器** 与外接 **GY-30（BH1750）** 数字光照模块。

---

## 系统整体架构

```mermaid
flowchart LR
    SENS["环境传感器群 (DHT11 / BH1750 / ADC+DMA 烟雾光敏 / KQM6600)"] -->|"周期采样 / IDLE+二值信号量"| RTOS["STM32F103ZET6 + FreeRTOS 7任务内核"]
    VOICE["SU-03T 离线语音模块 (UART4 9600bps)"] -->|"IDLE+事件组 / AA 55 协议"| RTOS
    KEY["板载按键 (PA0 / PC4~6)"] -->|"10ms 周期扫描"| RTOS
    RTOS -->|"5ms 周期刷新 + 1s 软件定时器"| LCD["FSMC 16位并口 320x240 LCD (LVGL v7.11)"]
    RTOS -->|"阈值联动与告警"| ACT["LED1~4 照明与夜灯 / BEEP 声光报警 (PC0)"]
    RTOS -->|"SPI2 参数读写 (0x010000)"| FLASH["W25Q64 外部 Flash (SoftAP 配网参数)"]
    RTOS <-->|"USART3 115200bps AT + 透传"| ESP["ESP8266 Wi-Fi 模组"]
    ESP -->|"HTTP GET 授时与天气"| WEB["淘宝时间戳 (RTC同步) / 心知天气"]
    ESP <-->|"Paho MQTT (TCP 1883)"| CLOUD["OneNET 物模型平台 (每3s上报 + 下行双向控制)"]
```

---

## 核心技术亮点

1. **FreeRTOS 全栈 IPC 协同调度（拒绝裸机轮询阻塞）**
   - 配置 `1 kHz` 系统节拍与 `17 KB` 动态堆空间，合理划分 7 个独立功能任务与 1 个 `1 s` 软件定时器；
   - **中断与任务零拷贝解耦**：`USART2` 空闲中断（KQM6600）释放二值信号量 `xSemaphore_KQM`、`UART4` 空闲中断（SU-03T）置位事件组 `xCreatedEventGroup_SU03T` 精确唤醒高优先级解析任务，彻底消除串口不定长帧等待对 UI 刷屏的阻塞；
   - **系统健壮性保障**：开启 `vApplicationTickHook` 驱动 `lv_tick_inc(1)`、互斥量保护多任务串口日志输出，并启用栈溢出检测钩子与内存分配失败钩子，配合 `uxTaskGetStackHighWaterMark` 监控各任务栈水位。
2. **LVGL v7.11 + NXP GUI Guider 本地可视化界面**
   - 通过 **FSMC Bank1 NORSRAM4**（16 位并口）高速驱动 `320×240 RGB565` TFT-LCD，为 LVGL 分配 `20 KB` 专用内存池及 `320×10` 像素行缓冲，每 `5 ms` 稳定刷新无撕裂；
   - 使用 NXP **GUI Guider** 设计主界面并导出一整套自定义 12/24 号宋体中文字库与 4 枚图标资源（温湿度/光照/天气），同屏实时呈现 RTC 日期时间、实时天气温度、空气温湿度、烟雾数值及进度条（`0~2000` 线性映射 `0~100%`）、BH1750/光敏双路光照、系统运行时长及客厅灯/夜灯双向同步开关。
3. **自动环境监测联动与越限预警**
   - `vSensorTaskCode` 每秒轮询多路物理量并执行边缘侧闭环控制：
     - **智能夜灯联动**：当高精度数字光照计 `BH1750 < 20.0 lx` 时自动开启夜灯（`LED3/LED4`）并同步点亮 LVGL 屏幕开关 `screen_switch_nightlight`；光线恢复后自动熄灯复位；
     - **双维度安全告警**：当 `ADC` 烟雾浓度超标（`> 2000`）或环境温度越限（`> 30.0 ℃`）时立即拉响蜂鸣器（`PC0`）进行现场声光预警。
4. **ESP8266 SoftAP 免烧录配网 + 四段式联网状态机**
   - **免二次烧录配网**：开机检索外部 `W25Q64` Flash `0x010000` 扇区的 `0x55AA` 魔数标记；若未配网，自动启动 SoftAP 热点（`Demo_Smart`）并建立 `192.168.4.1:8080` TCP 服务端，解析手机发送的 `SET:WiFi名,WiFi密码,设备名,产品ID,鉴权密码` 写入 Flash 后自动软复位生效；
   - **高可靠联网状态机（`NET_State 0 → 5`）**：依次连接淘宝服务器解析网络时间戳校准内部 **RTC（+8 时区）** → HTTP 请求心知天气实时解析天气现象与温度上屏 → 建立 OneNET TCP 透传通道完成 **Paho MQTT** 登录与属性订阅 → 每 `3 s` 上传 8 项物模型属性并实时解析下行 JSON 控制硬件同步回复真实 `msg_id`。
5. **SU-03T 离线语音双向控制与主动播报**
   - 基于 `UART4` 自定义 `AA 55 ... 55 AA` 二进制帧，既支持全屋灯/夜灯离线语音控制，又能根据语音查询实时抓取传感器数据与 RTC 时间，拼接 64-bit IEEE-754 双精度浮点数或 32-bit 整型报文驱动语音芯片精准播报。

---

## FreeRTOS 多任务与 IPC 调度设计

配置详见 [`FreeRTOSConfig.h`](firmware/user/FreeRTOSConfig.h) 与 [`main.c`](firmware/user/main.c)：

| 任务 / 定时器名称 | 入口函数 | 堆栈(字) | 优先级 | 触发机制 / 周期 | 核心职责 |
| :--- | :--- | :---: | :---: | :--- | :--- |
| **LVGL 界面刷新** | `vLvglTaskCode` | `512` | `5` | `5 ms` 绝对延时 | 加载 `guider_ui.screen` 并调度 `lv_task_handler()` |
| **离线语音解析** | `vTaskSU03TCode` | `128` | `4` | `UART4` 事件组 (`SU03T_BIT_0`) | 解析 `AA 55` 语音指令控制外设或语音播报环境参数 |
| **空气质量解析** | `vTaskKQMCode` | `128` | `3` | `USART2` 二值信号量 | 解析 `KQM6600` 8 字节协议帧（VOC / CH2O / CO2） |
| **环境感知与告警** | `vSensorTaskCode` | `256` | `3` | `1000 ms` 绝对延时 | 采集温湿度/烟雾/光照；执行夜灯自动联动与超限蜂鸣告警 |
| **联网与 MQTT** | `vNETTaskFunction` | `512` | `3` | `10 ms` 周期调度 | 驱动 `NET_State 0~5` 状态机，每 3 s 上报数据并响应下行 |
| **按键扫描** | `vTaskKEYCode` | `128` | `2` | `10 ms` 绝对延时 | 4 路按键短按/长按消抖检测与屏幕页面切换 |
| **系统监控预留** | `vTaskLED1Code` | `88` | `1` | 按需启用 | LED 心跳与 `uxTaskGetStackHighWaterMark` 栈水位打印 |
| **UI 刷新定时器** | `vCallback1SFunction` | 软件定时器 | `max-1` | `1000 ms` 自动重装载 | 统一刷新 RTC 时钟、温湿度、烟雾进度条、光照与运行时长 |

---

## 硬件外设与引脚映射

主控为 **STM32F103ZET6**（LQFP144，72 MHz），底层采用 STM32 标准外设库（`USE_STDPERIPH_DRIVER`）：

| 外设 / 传感器模块 | STM32 接口与引脚 | 关键通信/驱动参数 |
| :--- | :--- | :--- |
| **TFT-LCD 彩屏** | `FSMC_Bank1_NORSRAM4` (`A10/NE4`, `PD0/1/4/5/8~10/14/15`, `PE7~15`, `PG0/12`), 背光 `PB0` | 16 位并口 `320×240` 横屏，`0x6C0007FE` 命令 / `0x6C000800` 数据 |
| **DHT11 温湿度** | `PG11` | 单总线时序读取温度（℃）与湿度（%RH） |
| **BH1750 数字光照** | `PB6` (`SCL`), `PB7` (`SDA`) | 软件模拟 I2C，器件地址 `0x23`（左移写 `0x46`） |
| **光敏电阻 & 烟雾传感器** | `PA5` (`ADC1_IN5`, Rank 1), `PC1` (`ADC1_IN11`, Rank 2) | `ADC1` 12MHz 扫描连续模式 + `DMA1_Channel1` 循环搬运 5 次均值 |
| **KQM6600 空气检测** | `USART2`：`PA2` (`TX`), `PA3` (`RX`) | `9600 bps 8N1` + IDLE 中断；8 字节帧头 `0x5F` + 和校验（VOC/CH2O/CO2） |
| **SU-03T 离线语音** | `UART4`：`PC10` (`TX`), `PC11` (`RX`) | `9600 bps 8N1` + IDLE 中断；自定义 `AA 55 ... 55 AA` 收发协议 |
| **ESP8266 Wi-Fi 模组** | `USART3`：`PB10` (`TX`), `PB11` (`RX`), `PE6` (`EN/RST`) | `115200 bps 8N1` + IDLE 中断；上电硬件复位后 AT 指令/透传驱动 |
| **W25Q64 SPI Flash** | `SPI2`：`PB12` (`CS`), `PB13` (`SCK`), `PB14` (`MISO`), `PB15` (`MOSI`) | `18 MHz` SPI；`0x010000` 扇区存储 `Device_Config_t` (`0x55AA`) |
| **调试串口 & 执行外设** | `USART1 (PA9/PA10)`, `LED1~4 (PE2~PE5)`, `RGB (PA6/7/8)`, `BEEP (PC0)`, `Relay (PA11)`, `KEY (PA0/PC4~6)` | `UART1 115200 bps` 日志转发；`LED1/2` 客厅灯，`LED3/4` 夜灯，`PC0` 报警蜂鸣 |

---

## 联网状态机与云端通信协议

### 1. SoftAP 免烧录配网流程（首次开机）
若外部 Flash（`CFG_FLASH_ADDR = 0x010000`）尚未写入 `ConfigFlag == 0x55AA`：
1. 系统阻塞进入 `ESP_AP_Config_Mode()`，开启热点 **`Demo_Smart`**（默认密码 `12345678`）并启动端口 `192.168.4.1:8080`；
2. 手机连接热点后通过 TCP 客户端发送逗号分隔配置串：
   ```text
   SET:<WiFi名称>,<WiFi密码>,<OneNET设备名>,<OneNET产品ID>,<OneNET鉴权Token>
   ```
3. 固件解析写入 W25Q64 并置位 `0x55AA`，随后触发 `NVIC_SystemReset()` 自动连接目标路由器与云平台。

### 2. 四阶段联网流程 & OneNET 物模型报文
- **`NET_State = 0`**：连接 `acs.m.taobao.com:80` 抓取时间戳，叠加东八区偏移（`+ 8 * 3600`）写入片内 **RTC**；
- **`NET_State = 1`**：请求 `api.seniverse.com:80` 解析郑州天气现象与实时气温并更新 `guider_ui.screen_label_weather`；
- **`NET_State = 2 ~ 4`**：连接 `mqtts.heclouds.com:1883`，基于 `Paho MQTTPacket` 发送携带 OneNET 三要素的 Connect 报文并订阅下行 Topic `$sys/<ProductID>/<DeviceName>/thing/property/set`；
- **`NET_State = 5`**：
  - **每 3 s 上行上报**至 `$sys/<ProductID>/<DeviceName>/thing/property/post`：包含 `temp`、`hum`、`smoke`、`light`、`VOC`、`CO2`、`Switch_LED`、`Switch_2` 共 8 项物模型属性；
  - **即时响应下行**：收到 `0x30` 特征头 PUBLISH 报文后，动态提取平台随机下发的 `"id":"..."` 字段，解析 `Switch_LED`（控制 `LED1/2` 与 UI `screen_switch_light1`）及 `Switch_2`（控制 `LED3/4` 与 UI `screen_switch_nightlight`），并携带原 `msg_id` 回复 `$sys/.../thing/property/set_reply`。

---

## 离线语音交互协议

`SU-03T` 与 `STM32 UART4` 采用定长 `AA 55 ... 55 AA` 双向协议（详见 [`su03t.c`](firmware/user/API/su03t.c)）：

| 语音命令码 (`R_Buff[3]`) | 触发动作 | 下位机回传报文 / 硬件执行 |
| :---: | :--- | :--- |
| `0x01` / `0x02` | 全开 / 全关照明 | 同时开启或关闭 `LED1~LED4` |
| `0x03` / `0x04` | 播报 VOC / 甲醛 | 发送消息号 `0x01 / 0x02` + `8B IEEE-754 double` 浓度数值 |
| `0x05` | 播报 CO2 浓度 | 发送消息号 `0x03` + `4B int32` CO2 (ppm) |
| `0x06` | 语音问询当前时间 | 独立抓取 RTC 时分发送 `0x04` 消息（`Hour`, `Min`），避免多任务指针冲突 |
| `0x07` / `0x08` | 打开 / 关闭夜灯 | 单独开关 `LED3 / LED4` |
| `0x09` / `0x0A` / `0x0B` | 播报温度 / 湿度 / 烟雾 | 发送消息号 `0x05 / 0x06 / 0x07` + `4B int32` 实时采集值 |

---

## 仓库目录结构与编译说明

```text
STM32-FreeRTOS-LVGL-SmartEnv/
├── docs/
│   └── images/                          # 项目界面设计与实机运行截图
│       ├── 01_gui_guider_ui_design.png  # NXP GUI Guider 界面设计图
│       └── 02_hardware_demo_running.jpg # STM32 硬件台架与 LVGL 真机运行实拍
├── firmware/
│   ├── project/
│   │   ├── Demo.uvprojx                 # Keil uVision5 工程（开箱即编译，195项引用已校验）
│   │   └── EventRecorderStub.scvd
│   ├── user/
│   │   ├── main.c / main.h              # FreeRTOS 多任务创建、IPC 调度、联网与联动业务主逻辑
│   │   ├── FreeRTOSConfig.h             # 1kHz 节拍、17KB 堆与 LVGL TickHook 配置
│   │   └── API/                         # DHT11/BH1750/ADC+DMA/KQM6600/SU03T/ESP8266/W25Q64/FSMC LCD 驱动
│   ├── freertos/                        # FreeRTOS 内核源码及 Cortex-M3 RVDS 移植层
│   ├── lvgl/
│   │   ├── lv_conf.h / lvgl.h           # LVGL v7.11 核心配置（320x240 RGB565, 20KB MEM）
│   │   ├── porting/                     # FSMC LCD 刷屏移植层 (lv_port_disp.c)
│   │   ├── generated/                   # GUI Guider 导出的界面逻辑、中文字库与图标数组
│   │   └── src/                         # LVGL v7.11 核心库源码
│   ├── mqtt/                            # Eclipse Paho Embedded C (MQTTPacket)
│   ├── STM32F10x_StdPeriph_Driver/      # STM32F10x 标准外设驱动库
│   └── startup/                         # startup_stm32f10x_hd.s
├── ui/
│   └── SmartHome_UI/                    # NXP GUI Guider 原始 UI 工程
│       ├── SmartHome_UI.guiguider       # GUI Guider 工程文件（已改为相对资源路径）
│       ├── custom/                      # 自定义代码钩子
│       ├── generated/                   # 界面生成代码快照
│       └── import/                      # 原始 PNG 图标与 TTF/WOFF 字体资产
├── .gitignore
├── LICENSE
└── README.md
```

### 编译与二次开发
1. **Keil MDK 编译烧录**：使用 Keil uVision 5 打开 [`firmware/project/Demo.uvprojx`](firmware/project/Demo.uvprojx)，选择目标芯片 `STM32F103ZE`，点击 `Build` 即可生成 `.hex/.axf/.bin` 并通过 ST-Link/DAP-Link 下载。
2. **GUI Guider 界面二次编辑**：使用 NXP GUI Guider 打开 [`ui/SmartHome_UI/SmartHome_UI.guiguider`](ui/SmartHome_UI/SmartHome_UI.guiguider) 可直接编辑控件与字库并重新导出 C 代码同步至 `firmware/lvgl/generated/`。

---

## 安全配置说明

为保护个人隐私与云端账号安全，开源前已对仓库内所有敏感凭据完成占位符替换，实际部署前请按需配置：
1. **心知天气 API Key**：请在 [`firmware/user/API/esp.c`](firmware/user/API/esp.c) 中将 `YOUR_SENIVERSE_API_KEY` 替换为你自己申请的心知天气私钥；
2. **Wi-Fi 与 OneNET 三要素**：推荐直接通过开机 **SoftAP 配网模式（`Demo_Smart` / `192.168.4.1:8080`）** 无线写入外部 W25Q64 Flash，或按需参考 [`firmware/user/API/mqtt.h`](firmware/user/API/mqtt.h) 与 [`firmware/user/API/app.c`](firmware/user/API/app.c) 中的占位符格式填入本地默认参数。

---

## 关联开源项目

- **STM32 动力电池 BMS 全栈项目**：[11h-11/STM32-BQ76920-BMS](https://github.com/11h-11/STM32-BQ76920-BMS)（`STM32F103C6T6 + BQ76920` BMS 固件 + 防变砖 RS485 IAP Bootloader + C++ Qt 6 上位机）
- **STM32G431 FOC 无刷电机驱动器**：[11h-11/STM32G431-FOC-Motor-Control](https://github.com/11h-11/STM32G431-FOC-Motor-Control)（`10 kHz` 下桥三电阻 FOC + Simulink MBD 非线性磁链无感与有感在线融合 + FDCAN + VOFA+）
