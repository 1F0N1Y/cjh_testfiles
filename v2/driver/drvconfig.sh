#!/bin/bash
# drvconfig.sh - RK3588 驱动一键部署脚本
# 用法：bash drvconfig.sh
# 在每块板上执行一次即可完成配置

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
MODULE_DIR="/opt/rk3588_modules"
SERVICE_DIR="/etc/systemd/system"

# 颜色输出
GREEN='\033[0;32m'
RED='\033[0;31m'
NC='\033[0m'

log()  { echo -e "${GREEN}[✓]${NC} $1"; }
err()  { echo -e "${RED}[✗]${NC} $1"; exit 1; }
step() { echo; echo ">>> $1"; }

[ "$(id -u)" -eq 0 ] || err "请用 root 运行此脚本"

# ── Step 1: 创建目录并复制文件 ──────────────────────────
step "1/6  部署模块文件到 $MODULE_DIR"
mkdir -p "$MODULE_DIR"
cp "$SCRIPT_DIR"/*.ko  "$MODULE_DIR/"
cp "$SCRIPT_DIR"/*.sh  "$MODULE_DIR/"
chown -R root:root     "$MODULE_DIR"
chmod 755              "$MODULE_DIR"
chmod 644              "$MODULE_DIR"/*.ko
chmod 755              "$MODULE_DIR"/*.sh
# 防止普通用户误删 ko 文件
chattr +i "$MODULE_DIR"/*.ko
log "文件部署完成"

# ── Step 2: 修复 install_pcie_drv.sh 中的相对路径 ───────
step "2/6  修复驱动脚本路径"
sed -i "s|insmod -f sprd_pcie.ko|insmod -f $MODULE_DIR/sprd_pcie.ko|g" \
    "$MODULE_DIR/install_pcie_drv.sh"
log "路径修复完成"

# ── Step 3: 创建 IRQ/PCIe 基础驱动 service ──────────────
step "3/6  创建基础驱动 systemd service"
cat > "$SERVICE_DIR/rk3588-base-drivers.service" << EOF
[Unit]
Description=RK3588 Base IRQ and PCIe Drivers
DefaultDependencies=no
After=local-fs.target

[Service]
Type=oneshot
RemainAfterExit=yes
ExecStart=/sbin/insmod $MODULE_DIR/pcie_driver.ko -f
ExecStartPost=/sbin/insmod $MODULE_DIR/422_irq_drv.ko
ExecStartPost=/sbin/insmod $MODULE_DIR/flexray_irq_drv.ko
ExecStartPost=/sbin/insmod $MODULE_DIR/imu_irq_drv.ko
ExecStartPost=/sbin/insmod $MODULE_DIR/wd_irq_drv.ko

[Install]
WantedBy=multi-user.target
EOF
log "rk3588-base-drivers.service 创建完成"

# ── Step 4: 创建 5G 驱动 + 拨号 service ─────────────────
step "4/6  创建 5G 驱动 systemd service"
cat > "$SERVICE_DIR/rk3588-5g.service" << EOF
[Unit]
Description=RK3588 5G Module Driver and Dial-up
After=rk3588-base-drivers.service
Requires=rk3588-base-drivers.service

[Service]
Type=oneshot
RemainAfterExit=yes
WorkingDirectory=$MODULE_DIR
ExecStart=$MODULE_DIR/install_pcie_drv.sh
ExecStartPost=/bin/sleep 10
ExecStartPost=/sbin/udhcpc -i pcie0 -b -t 10 -T 3
TimeoutStartSec=120

[Install]
WantedBy=multi-user.target
EOF
log "rk3588-5g.service 创建完成"

# ── Step 5: 创建摄像头初始化 service ────────────────────
step "5/6  创建摄像头初始化 systemd service"
cat > "$SERVICE_DIR/rk3588-camera.service" << EOF
[Unit]
Description=RK3588 8-Channel Camera Init (Senyun)
# i2c 依赖基础驱动，但不依赖 5G，两者可以并行启动
After=rk3588-base-drivers.service
Requires=rk3588-base-drivers.service

[Service]
Type=oneshot
RemainAfterExit=yes
ExecStart=$MODULE_DIR/senyun8cam.sh
# 脚本有大量 sleep 0.3，总耗时约 30 秒，给足余量
TimeoutStartSec=120
# i2c 设备偶尔未就绪，失败允许重试一次
Restart=on-failure
RestartSec=5
StartLimitBurst=2

[Install]
WantedBy=multi-user.target
EOF
log "rk3588-camera.service 创建完成"

# ── Step 6: 启用服务 ─────────────────────────────────────
step "6/6  启用开机自启"
systemctl daemon-reload
systemctl enable rk3588-base-drivers.service
systemctl enable rk3588-5g.service
systemctl enable rk3588-camera.service
log "服务已启用"

echo
echo "════════════════════════════════════"
echo " 部署完成！建议重启验证："
echo "   reboot"
echo
echo " 或立即手动启动测试："
echo "   systemctl start rk3588-base-drivers.service"
echo "   systemctl start rk3588-5g.service"
echo "   systemctl start rk3588-camera.service"
echo
echo " 查看日志："
echo "   journalctl -u rk3588-base-drivers.service"
echo "   journalctl -u rk3588-5g.service -f"
echo "   journalctl -u rk3588-camera.service -f"
echo "════════════════════════════════════"