#!/bin/bash
# setup.sh - RK3588 系统一键部署脚本
# 整合驱动模块、应用程序和系统服务，在目标板上执行一次即可完成配置
# 用法：sudo bash setup.sh [--boot-img <文件>] [--boot-dev <设备>] [--user <用户名>]

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
MODULE_DIR="/opt/rk3588_modules"
SERVICE_DIR="/etc/systemd/system"
BIN_DIR="/usr/local/bin"

# 可配置项（可用命令行参数覆盖）
BOOT_IMG="$SCRIPT_DIR/boot.img"
BOOT_DEV="/dev/mmcblk0p3"
TARGET_USER="Tronlong"
BOOT_IMG_EXPLICIT=0

GREEN='\033[0;32m'
RED='\033[0;31m'
NC='\033[0m'

log()  { echo -e "${GREEN}[✓]${NC} $1"; }
err()  { echo -e "${RED}[✗]${NC} $1"; exit 1; }
step() { echo; echo ">>> $1"; }

usage() {
    cat << EOF
用法: sudo bash setup.sh [选项]

选项:
  --boot-img <文件>   boot 镜像文件名（默认 boot.img，可传带日期后缀的名字）
  --boot-dev <设备>   刷写目标分区（默认 /dev/mmcblk0p3）
  --user <用户名>     配置 ROS 环境的用户（默认 Tronlong）
  -h, --help          显示本帮助
EOF
    exit 0
}

while [ $# -gt 0 ]; do
    case "$1" in
        --boot-img) [ $# -ge 2 ] || err "--boot-img 缺少参数"; BOOT_IMG="$2"; BOOT_IMG_EXPLICIT=1; shift 2 ;;
        --boot-dev) [ $# -ge 2 ] || err "--boot-dev 缺少参数"; BOOT_DEV="$2"; shift 2 ;;
        --user)     [ $# -ge 2 ] || err "--user 缺少参数"; TARGET_USER="$2"; shift 2 ;;
        -h|--help)  usage ;;
        *)          err "未知参数: $1（用 --help 查看用法）" ;;
    esac
done

# 相对路径按脚本所在目录解析
case "$BOOT_IMG" in
    /*) ;;
    *)  BOOT_IMG="$SCRIPT_DIR/$BOOT_IMG" ;;
esac

[ "$(id -u)" -eq 0 ] || err "请用 root 运行此脚本"

mkdir -p /data
log "已创建/data目录"

# ── Step 1: 刷写 boot.img ──────────────────────────────
step "1/11  刷写 boot 镜像到 $BOOT_DEV"
if [ -f "$BOOT_IMG" ]; then
    dd if="$BOOT_IMG" of="$BOOT_DEV" bs=4M status=progress
    log "$(basename "$BOOT_IMG") 刷写完成"
elif [ "$BOOT_IMG_EXPLICIT" -eq 1 ]; then
    err "未找到指定镜像: $BOOT_IMG"
else
    log "未找到默认 boot.img，跳过刷写（可用 --boot-img 指定其他文件名）"
    ls "$SCRIPT_DIR"/boot*.img 2>/dev/null || true
fi

# ── Step 2: 部署内核驱动模块 ──────────────────────────
step "2/11  部署驱动模块到 $MODULE_DIR"
mkdir -p "$MODULE_DIR"
chattr -i "$MODULE_DIR"/*.ko 2>/dev/null || true
cp "$SCRIPT_DIR/driver"/*.ko "$MODULE_DIR/"
chown -R root:root "$MODULE_DIR"
chmod 755 "$MODULE_DIR"
chmod 644 "$MODULE_DIR"/*.ko
chattr +i "$MODULE_DIR"/*.ko
log "驱动模块部署完成"

# ── Step 3: 部署辅助脚本 ──────────────────────────────
step "3/11  部署辅助脚本"
cp "$SCRIPT_DIR/driver/install_pcie_drv.sh" "$MODULE_DIR/"
cp "$SCRIPT_DIR/driver/senyun8cam.sh"   "$MODULE_DIR/"
chmod 755 "$MODULE_DIR/install_pcie_drv.sh"
chmod 755 "$MODULE_DIR/senyun8cam.sh"
# 修复 install_pcie_drv.sh 中 sprd_pcie.ko 的相对路径
sed -i "s|insmod -f sprd_pcie.ko|insmod -f $MODULE_DIR/sprd_pcie.ko|g" \
    "$MODULE_DIR/install_pcie_drv.sh"
log "辅助脚本部署完成"

# ── Step 4: 创建基础驱动 systemd service ──────────────
step "4/11  创建基础驱动 service"
cat > "$SERVICE_DIR/rk3588-base-drivers.service" << 'EOF'
[Unit]
Description=RK3588 Base IRQ and PCIe Drivers
DefaultDependencies=no
After=local-fs.target

[Service]
Type=oneshot
RemainAfterExit=yes
ExecStart=/sbin/insmod /opt/rk3588_modules/pcie_driver.ko -f
ExecStartPost=/sbin/insmod /opt/rk3588_modules/422_irq_drv.ko
ExecStartPost=/sbin/insmod /opt/rk3588_modules/flexray_irq_drv.ko
ExecStartPost=/sbin/insmod /opt/rk3588_modules/imu_irq_drv.ko
ExecStartPost=/sbin/insmod /opt/rk3588_modules/wd_irq_drv.ko

[Install]
WantedBy=multi-user.target
EOF
log "rk3588-base-drivers.service 创建完成"

# ── Step 5: 创建 5G 驱动 + 拨号 service ────────────────
step "5/11  创建 5G 驱动 service"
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

# ── Step 6: 创建摄像头初始化 service ──────────────────
step "6/11  创建摄像头 service"
cat > "$SERVICE_DIR/rk3588-camera.service" << EOF
[Unit]
Description=RK3588 8-Channel Camera Init (Senyun)
After=rk3588-base-drivers.service
Requires=rk3588-base-drivers.service

[Service]
Type=oneshot
RemainAfterExit=yes
ExecStart=$MODULE_DIR/senyun8cam.sh
TimeoutStartSec=120
Restart=on-failure
RestartSec=5
StartLimitBurst=2

[Install]
WantedBy=multi-user.target
EOF
log "rk3588-camera.service 创建完成"

# ── Step 7: 配置静态 IP ────────────────────────────────
step "7/11  配置静态 IP (eth0/eth1)"
cat > "$SERVICE_DIR/rk3588-static-ip.service" << 'EOF'
[Unit]
Description=RK3588 Static IP Configuration (eth0/eth1)
After=network.target

[Service]
Type=oneshot
RemainAfterExit=yes
ExecStart=/usr/bin/nmcli dev set eth0 managed no
ExecStartPost=/usr/bin/nmcli dev set eth1 managed no
ExecStartPost=/sbin/ifconfig eth0 192.168.137.10
ExecStartPost=/sbin/ifconfig eth1 192.168.138.10

[Install]
WantedBy=multi-user.target
EOF
log "rk3588-static-ip.service 创建完成"

# ── Step 8: 部署应用程序 ────────────────────────────────
step "8/11  部署应用程序"
systemctl stop charge.service thread_led.service 2>/dev/null || true
cp "$SCRIPT_DIR/deploy/charge"     "$BIN_DIR/"
cp "$SCRIPT_DIR/deploy/thread_led" "$BIN_DIR/"
chmod +x "$BIN_DIR/charge"
chmod +x "$BIN_DIR/thread_led"
log "应用程序部署完成"

# ── Step 9: 部署应用 service ────────────────────────────
step "9/11  部署应用 service"
cp "$SCRIPT_DIR/deploy/charge.service"     "$SERVICE_DIR/"
cp "$SCRIPT_DIR/deploy/thread_led.service" "$SERVICE_DIR/"
log "应用 service 部署完成"

# ── Step 10: 启用所有服务 ───────────────────────────────
step "10/11  启用开机自启"
systemctl daemon-reload
systemctl enable rk3588-base-drivers.service
systemctl enable rk3588-5g.service
systemctl enable rk3588-camera.service
systemctl enable rk3588-static-ip.service
systemctl enable charge.service
systemctl enable thread_led.service
systemctl restart charge.service thread_led.service 2>/dev/null || true
log "所有服务已启用"

# ── Step 11: 配置 ROS 环境 ──────────────────────────────
step "11/11  配置 ROS 环境（用户: $TARGET_USER）"
BASHRC="/home/$TARGET_USER/.bashrc"
if [ ! -d "/home/$TARGET_USER" ]; then
    log "用户目录 /home/$TARGET_USER 不存在，跳过 ROS 环境配置"
elif ! grep -q "ros/noetic/setup.bash" "$BASHRC" 2>/dev/null; then
    echo "source /opt/ros/noetic/setup.bash" >> "$BASHRC"
    log "ROS 环境已写入 $BASHRC"
else
    log "ROS 环境已存在，跳过"
fi

echo
echo "════════════════════════════════════"
echo " 部署完成！建议重启验证："
echo "   reboot"
echo
echo " 或立即手动启动："
echo "   systemctl start rk3588-base-drivers.service"
echo "   systemctl start rk3588-5g.service"
echo "   systemctl start rk3588-camera.service"
echo "   systemctl start rk3588-static-ip.service"
echo "   systemctl start charge.service"
echo "   systemctl start thread_led.service"
echo
echo " 手动测试应用时注意（避免 I2C 冲突）："
echo "   systemctl stop charge.service"
echo "   ./charge                       # 手动测试"
echo "   systemctl start charge.service"
echo "════════════════════════════════════"
