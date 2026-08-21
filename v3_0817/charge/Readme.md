### 概述

本工程基于 RK3588 平台开发，在 BQ25703 充电管理基础上集成 CW2017 电量计芯片，通过电量计采集单芯电压并换算为 4S 电池组总电压，再经查表法计算 SOC 百分比。两颗芯片共用 I2C 总线（`/dev/i2c-2`），BQ25703 地址 `0x6b`，CW2017 地址 `0x63`。

---

## 一、充电管理 API（BQ25703）

函数原型见 `charge.h`。

```c
void ChargeInit(int fd);
```
**功能描述**：初始化 BQ25703 设备，配置充电使能、低功耗/看门狗、IBAT 输出缓冲、ADC 使能等核心寄存器。

**参数**：
- `fd`：文件描述符

**返回值**：无。

---

```c
int  OpenFile(char* path);
```
**功能描述**：打开指定的 I2C 设备文件，并设置 I2C 从设备地址为 BQ25703 的默认地址（0x6b）。

**参数**：
- `path`：I2C 设备文件路径

**返回值**：
- `成功`：返回大于 0 的设备文件描述符
- `失败`：返回 -1 并通过 perror 打印错误信息

---

```c
void bqWriteRegister(int fd, uint8_t addr, uint8_t value);
```
**功能描述**：向 BQ25703 指定地址的单个 8 位寄存器写入数据。

**参数**：
- `fd`：文件描述符
- `addr`：目标寄存器地址（8 位）
- `value`：要写入的 8 位数据

**返回值**：无。

---

```c
void WriteTwoRegister(int fd, uint8_t MSB, uint8_t LSB, uint16_t value);
```
**功能描述**：向 BQ25703 的两个连续寄存器（LSB + MSB）写入 16 位数据。

**参数**：
- `fd`：文件描述符
- `MSB`：高字节寄存器地址
- `LSB`：低字节寄存器地址
- `value`：要写入的 16 位数据

**返回值**：无。

---

```c
char bqReadRegister(int fd, char addr);
```
**功能描述**：从 BQ25703 指定地址的单个 8 位寄存器读取数据。

**参数**：
- `fd`：文件描述符
- `addr`：寄存器地址

**返回值**：寄存器的 8 位值。

---

```c
void ResetAll(int fd);
```
**功能描述**：复位 BQ25703 设备所有配置，恢复至默认状态。

**参数**：
- `fd`：文件描述符

**返回值**：无。

---

```c
void SetVoltage(int fd, int voltage);
```
**功能描述**：配置 BQ25703 的充电截止电压。

**参数**：
- `fd`：文件描述符
- `voltage`：充电电压，可选 `VOLTAGE_12V6`（3S 锂电池 12.6V）或 `VOLTAGE_16V8`（4S 锂电池 16.8V）

**返回值**：无。

---

```c
void SetCurrent(int fd, int current);
```
**功能描述**：配置 BQ25703 的充电电流。

**参数**：
- `fd`：文件描述符
- `current`：充电电流，可选 `CURRENT_1000MA`、`CURRENT_1500MA`、`CURRENT_2000MA`、`CURRENT_2500MA`、`CURRENT_3000MA`

**返回值**：无。

---

```c
int ReadChargeCurrent(int fd);
```
**功能描述**：读取 BQ25703 采集的充电电流值。

**参数**：
- `fd`：文件描述符

**返回值**：充电电流值（单位：mA）。

---

```c
int ReadChargeVoltage(int fd);
```
**功能描述**：读取 BQ25703 采集的充电电压值。

**参数**：
- `fd`：文件描述符

**返回值**：充电电压值（单位：mV）。

---

```c
int StartCharge(int fd, int status);
```
**功能描述**：使能或禁止充电功能。

**参数**：
- `fd`：文件描述符
- `status`：`ON` 或 `OFF`

**返回值**：返回 0 表示成功。

---

```c
uint32_t GetVoltage(int fd);
```
**功能描述**：读取 BQ25703 ADC 采集的电池电压原始计算值（本版本不使用，改用 CW2017 VCELL）。

**参数**：
- `fd`：文件描述符

**返回值**：电池电压值（单位：mV），计算逻辑为 `OFFSET + bqReadRegister(fd, ADCVBAT_LSB) * 64`。

---

```c
float GetPercent(int fd);
```
**功能描述**：根据 BQ25703 ADC 电压查表计算 SOC 百分比（本版本不使用，改用 `GetPackVoltage()` + `GetPercentFromTable()`）。

**参数**：
- `fd`：文件描述符

**返回值**：电池电量百分比（0~100）。

---

```c
float GetPercentFromTable(uint32_t voltage_mv);
```
**功能描述**：根据 4S 电池组总电压，通过二分查找 + 线性插值查表得到 SOC 百分比。查找表 `soc_table.h` 包含 599 个采样点（10mV 步长，范围 10990~16970mV）。

**参数**：
- `voltage_mv`：4S 电池组总电压（单位：mV）

**返回值**：SOC 百分比（0.0~100.0），电压超出表范围时 clamp 到边界值。

---

```c
uint8_t IsChargerExist(int fd);
```
**功能描述**：检测充电器是否接入。

**参数**：
- `fd`：文件描述符

**返回值**：返回 1 表示充电器已接入，返回 0 表示未接入。

---

```c
uint8_t IsFastCharger(int fd);
```
**功能描述**：检测是否处于快速充电模式。

**参数**：
- `fd`：文件描述符

**返回值**：返回 1 表示处于快速充电模式，返回 0 表示未处于快速充电模式。

---

```c
void DebugStatus(int fd);
```
**功能描述**：读取并打印 BQ25703 的充电状态、ADC 采集的电压/电流等调试信息。

**参数**：
- `fd`：文件描述符

**返回值**：无。

---

## 二、电量计 API（CW2017）

函数原型见 `gasgauge.h`。

### 核心函数（主循环使用）

```c
void GaugeInit(int fd);
```
**功能描述**：初始化 CW2017 电量计，触发软复位。写入 `0x30`（SLEEP + RESET）→ 等待 5ms → 写入 `0x00`（正常模式）→ 等待 10ms。复位后芯片在 <10ms 内完成一次 ADC 转换。当前版本每次循环末尾调用此函数，利用 POR 转换窗口强制刷新 VCELL。

**参数**：
- `fd`：文件描述符

**返回值**：无。

---

```c
uint32_t GetPackVoltage(int fd);
```
**功能描述**：读取 CW2017 VCELL 寄存器，换算为 4S 电池组总电压。调用 `GetCellVoltage()` 获取单芯电压（µV）→ ÷1000 → ×4 → 得到电池组 mV。

**参数**：
- `fd`：文件描述符

**返回值**：4S 电池组总电压（单位：mV）。

---

### 底层 I2C 函数

```c
void cwWriteRegister(int fd, uint8_t addr, uint8_t value);
```
**功能描述**：向 CW2017 指定寄存器写入 8 位数据，带 `flock` 保护。

```c
uint8_t cwReadRegister(int fd, char addr);
```
**功能描述**：从 CW2017 指定寄存器读取 8 位数据，带 `flock` 保护。

---

### 辅助函数（当前未使用）

```c
float GetCellVoltage(int fd);
```
读取单芯电压（µV），14 位 ADC，312.5 µV/LSB。被 `GetPackVoltage()` 内部调用。

```c
float GetPercentage(int fd);
```
读取 CW2017 自带 SOC 估算值。因无电池建模profile数据，此功能不可用。

```c
float GetIdVoltage(int fd);
```
读取 ID 引脚电压，可用于电池包识别。

```c
float GetTemper(int fd);
```
读取芯片温度（℃），未外接热敏电阻，此功能不可用。

---

### 数据流向

```
CW2017 VCELL (单芯µV) → GetPackVoltage() → 4S 电池组 mV
                         → GetPercentFromTable() → 查表 → SOC%
```

### 软复位机制

CW2017 ADC 存在不刷新问题（VCELL/SOC/TEMP 全部冻结）。当前方案：每次循环末尾调用 `GaugeInit()` 触发软复位，利用芯片 POR 后 <10ms 内的 ADC 转换获取新值。


