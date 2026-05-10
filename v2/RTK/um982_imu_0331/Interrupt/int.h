#ifndef __INT_H
#define __INT_H

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
#include <sys/ioctl.h>
#include <errno.h>

#define DEV_PATH_WD "/dev/wd_irq_dev"//wd
#define DEV_PATH_422 "/dev/422_irq_dev"//RS422
#define DEV_PATH_IMU "/dev/imu_irq_dev"//IMU
#define IOCTL_GPIO_IRQ_REG   _IOW('G', 1, struct trans_info)
#define IOCTL_GPIO_IRQ_UNREG _IOW('G', 2, int)

//引脚编号
#define MIC_IRQ_NUM         135
#define _429_IRQ_NUM        45
#define _422_IRQ_NUM        46
#define WD_IRQ_NUM          124
#define IMU_IRQ_NUM         116
#define _1553_IRQ_NUM       117
#define FLAXRAY_IRQ_NUM     123

// 中断名称
// #define GPIO_IRQ_NAME    "gpio_irq" //按键测试用

#define MIC_IRQ_NAME        "mic_irq"
#define _429_IRQ_NAME       "429_irq"
#define _422_IRQ_NAME       "422_irq"
#define WD_IRQ_NAME         "wd_irq"
#define IMU_IRQ_NAME        "imu_irq"
#define _1553_IRQ_NAME      "1553_irq"
#define FLAXRAY_IRQ_NAME    "flaxray_irq"

/* 向内核传递信息的结构体 */
struct trans_info {
    pid_t user_pid;     //当前程序的pid
    char* irq_name;     //中断名称
    int gpio_num;       //引脚编号
                        /*  设备    赋值
                            mic     135
                            429     45
                            422     46
                            wd      124
                            imu     116
                            1553    117
                            flaxray 123
                        */
    int signal;         //信号，需要不同的设备需要偏移
                        //通过signal(SIGRTMIN+0, signal_handler)来注册
                        /*  设备    赋值
                            mic     SIGRTMIN+0
                            429     SIGRTMIN+1
                            422     SIGRTMIN+2
                            wd      SIGRTMIN+3
                            imu     SIGRTMIN+4
                            1553    SIGRTMIN+5
                            flaxray SIGRTMIN+6  
                        */
    int edge;           //中断触发边沿
                        /*
                            0上升沿
                            1下降沿
                            2双边沿
                        */
};

extern int InterruptInit(int fd_422,int fd_wd,int fd_imu);








#endif
