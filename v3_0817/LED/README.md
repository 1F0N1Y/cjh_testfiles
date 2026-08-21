# thread_led 电量迁移更新文档

日期: 2026-08-17

## 1. 背景与问题

thread_led（LED 状态灯）原来直接读 `/dev/i2c-2` 上 BQ25703 充电芯片的 ADCVBAT 寄存器，用电压线性映射计算电量（旧版逻辑）。charge 服务用的是 CW2017 电量计 VCELL + 599 点查表插值（新版逻辑）。两者并存时有三个问题：

1. **复位序列冲突**：CW2017 休眠后 ADC 冻结，必须每秒复位（`GaugeInit` 写 CONFIG 0x30 → 5ms → 0x00 → 10ms）才能刷新。该序列不是原子的，另一进程在复位中途读会拿到垃圾值。
2. **配置互相覆盖**：thread_led 启动时的 `ChargeInit()` 会写 BQ25703 配置寄存器，覆盖 charge 服务的设置。
3. **计算精度**：线性映射 vs 查表插值，旧逻辑精度明显更差。

## 2. 新方案

**charge 独占电量计**（唯一复位+读取+计算者），每秒把算好的 percent 经 POSIX 消息队列 `/charge_mq` 推给 thread_led；thread_led 改为纯消费者，不再碰 `/dev/i2c-2`。

```
CW2017(0x63) + BQ25703(0x6b) ──/dev/i2c-2──> [charge] ──每1s: MSG_BATTERY{percent}──> /charge_mq ──> [thread_led] ──> LED 闪烁
SHT4x(0x44) ──/dev/i2c-0──> [thread_led temperature_thread] ──每1s: MSG_TEMPERATURE──> /charge_mq ──> control_thread
```

- **消息协议**（`v3/charge/mq_msg.h`，跨进程共享单头文件）：`Message { MsgType type; float value; }`，8 字节；队列 maxmsg=10。
- **超时行为**：control_thread 用 `mq_timedreceive` 2 秒超时；收不到消息（如 charge 被手动停止）时保持最后一次电量值闪烁。
- **队列所有权**：两端都 `O_CREAT`（谁先启动谁创建），**任何进程退出都不 unlink**。
- **发送端不阻塞**：charge 用 `O_NONBLOCK`，队列满（thread_led 未运行）时丢弃消息，不影响充电主循环。
- 温度传感器在 `/dev/i2c-0`，与 charge 不同总线，无冲突。

## 3. 改动清单

| 文件 | 改动 |
|------|------|
| `v3/charge/mq_msg.h` | 新建：共享消息协议头文件 |
| `v3/charge/main.c` | 每秒 `mq_send` percent；mq_open 失败每秒重试；EAGAIN 丢弃；充电状态机零改动 |
| `v3/LED/thread_led.c` | 删 battery_thread 和旧 BQ25703 读取；control_thread 改 mq_timedreceive；不再 unlink 队列 |
| `v3/LED/Makefile` | 新建：编译 thread_led.c + thermal.c，`-I../charge`，`-lpthread -lrt` |
| `v3/LED/charge.c/h` | 删除（旧线性映射代码，git 存档 9aa07d9 可找回） |
| `v3/deploy/charge`、`thread_led` | 重新编译的二进制 |
| `v3/deploy/thread_led.service` | 加 `After=charge.service`（首条电量更早到位，非硬依赖） |

**计划外的三个小改进**（测试中发现的问题顺手修复）：
- 温度线程：SHT4x 读写失败时原来会发送未初始化的垃圾温度（LED 随机快闪），改为跳过本轮、保持上次温度，下轮自动重试（不再 close fd，传感器恢复后自动续传）。
- main 加 `setbuf(stdout, NULL)`：systemd journal 实时可见日志（与 charge 一致）。
- 新增「模式切换」日志打印，便于 journalctl 调试；温度总线打不开时降级运行（只按电量闪灯）。

## 4. 编译与部署

```bash
make -C v3/charge
make -C v3/LED
cp v3/charge/charge    v3/deploy/charge
cp v3/LED/thread_led   v3/deploy/thread_led
```

- 开发机 Jetson 是 aarch64，本机 gcc 直接产出板端可运行二进制，无需交叉编译。
- `v3/setup.sh` 无需改动。
- **升级流程**：先 `systemctl stop charge thread_led` 再替换二进制（旧版 thread_led 退出时会 unlink 队列，混跑会短暂断链）。

## 5. 验证记录

**Jetson 本地模拟**（无 CW2017/SHT4x 硬件）：
- 模拟 producer 循环发 0/5/15/50/100% → LED 正确接收，档位切换：`0%→心跳、15%→慢闪、50%→常亮` ✓
- 杀掉 producer → 进程存活、保持最后档位（2 秒超时路径）✓
- 无消费者灌满队列 → 10 条成功 + 5 条 EAGAIN 丢弃，发送方不阻塞 ✓

**上板待验证清单**（RK3588）：
- [ ] `journalctl -u charge -u thread_led`：电量行与 LED 档位一致
- [ ] 拔充电器 → percent 下降触发心跳档；插回 → 恢复常亮
- [ ] `systemctl stop charge` → LED 保持最后电量；`systemctl start charge` → 自动恢复
- [ ] 高低温测试温度快闪报警档（>85℃）

## 6. 注意事项

- 修改 `Message` 结构体后需删除 `/dev/mqueue/charge_mq` 重建队列，否则 msgsize 不匹配 EINVAL。
- charge 停止期间 LED 保持最后电量值（设计行为，非故障）。
- 温度传感器故障时 LED 保持上次温度继续按电量闪灯（不再误报快闪）。

## 相关提交

| 提交 | 内容 |
|------|------|
| `01711ad` | 本次 mq 迁移 |
| `9aa07d9` | 旧版 LED 电量代码存档（删除前基线） |
| `1c2edd5` | setup.sh 参数化（--boot-img/--boot-dev/--user） |
| `e69554b` | v3 部署包 git 基线 |
