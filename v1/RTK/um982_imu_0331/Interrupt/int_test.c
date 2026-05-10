// app1.c
#include "int.h"
#include "sys/resource.h"
struct trans_info reg_info_wd;
struct trans_info reg_info_422;
struct trans_info reg_info_imu;
extern void interrupt_wd(int signum);
extern void interrupt_422(int signum);
extern void interrupt_imu(int signum);
/* 中断处理函数 */
void signal_handler(int signum) {
    
    printf("interrupt triggered %d,\n", signum);
}
int InterruptInit(int fd_422,int fd_wd,int fd_imu) {

////////////////////wd初始化////////////////////
    if (signal(SIGRTMIN+3, interrupt_wd) == SIG_ERR) {
        perror("WD register signal failed\n");
        exit(EXIT_FAILURE);
    }

    reg_info_wd.gpio_num = WD_IRQ_NUM;
    reg_info_wd.edge = 0;
    reg_info_wd.user_pid = getpid();
    reg_info_wd.signal = SIGRTMIN+3;
    reg_info_wd.irq_name = WD_IRQ_NAME;

    if (ioctl(fd_wd, IOCTL_GPIO_IRQ_REG, &reg_info_wd) < 0) {
        perror("WD register gpio failed\n");
        close(fd_wd);
        exit(EXIT_FAILURE);
    }
     printf("WD register gpio success\n");
////////////////////422初始化///////////////////
    if (signal(SIGRTMIN+2, interrupt_422) == SIG_ERR) {
        perror("422 register signal failed\n");
        exit(EXIT_FAILURE);
    }

    reg_info_422.gpio_num = _422_IRQ_NUM;
    reg_info_422.edge = 0;
    reg_info_422.user_pid = getpid();
    reg_info_422.signal = SIGRTMIN+2;
    reg_info_422.irq_name = _422_IRQ_NAME;

    if (ioctl(fd_422, IOCTL_GPIO_IRQ_REG, &reg_info_422) < 0) {
        perror("422 register gpio failed\n");
        close(fd_422);
        exit(EXIT_FAILURE);
    }
    printf("422 register gpio success\n");
////////////////////imu初始化///////////////////
    if (signal(SIGRTMIN+4, interrupt_imu) == SIG_ERR) {
        perror("IMU register signal failed\n");
        exit(EXIT_FAILURE);
    }

    reg_info_imu.gpio_num = IMU_IRQ_NUM;
    reg_info_imu.edge = 0;
    reg_info_imu.user_pid = getpid();
    reg_info_imu.signal = SIGRTMIN+4;
    reg_info_imu.irq_name = IMU_IRQ_NAME;

    if (ioctl(fd_imu, IOCTL_GPIO_IRQ_REG, &reg_info_imu) < 0) {
        perror("IMU register gpio failed\n");
        close(fd_imu);
        exit(EXIT_FAILURE);
    }
    printf("IMU register gpio success\n");
    return 0;
}