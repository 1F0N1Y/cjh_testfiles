// app1.c
#include "int.h"
#include "sys/resource.h"
struct trans_info reg_info;
extern void interrupt_flexray(int fd);
/* 中断处理函数 */
void signal_handler(int signum) {
    
    printf("interrupt triggered %d,\n", signum);
}
int InterruptInit(int fd) {


    if (signal(SIGRTMIN+6, interrupt_flexray) == SIG_ERR) {
        perror("register signal failed\n");
        exit(EXIT_FAILURE);
    }

    reg_info.gpio_num = FLAXRAY_IRQ_NUM;
    reg_info.edge = 1;
    reg_info.user_pid = getpid();
    reg_info.signal = SIGRTMIN+6;
    reg_info.irq_name = FLAXRAY_IRQ_NAME;

    if (ioctl(fd, IOCTL_GPIO_IRQ_REG, &reg_info) < 0) {
        perror("register gpio failed\n");
        close(fd);
        exit(EXIT_FAILURE);
    }
    printf("register gpio success\n");


    return 0;
}