#include <linux/module.h>
#include <linux/init.h>

// #include <linux/gpio.h>
// #include <linux/pinctrl/consumer.h>
#include <linux/gpio.h>
// #include <linux/rockchip-gpio.h> // 关键：Rockchip平台上下拉API依赖该头文件
// #include <linux/device.h>        // 设备指针相关定义
// #include <linux/gpio.h>
// #include <linux/device.h>
#include <linux/of_gpio.h>

#include <linux/interrupt.h>
#include <linux/delay.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/ioctl.h>
#include <linux/sched/signal.h>
#include <linux/spinlock.h>
#include <linux/fs.h>
//backup3尝试按键触发，内核发送信号，发生了内核错误


#define DEV_NAME "422_notify_dev"
#define DEV_MAJOR 0 // 自动分配
#define DEV_MINOR 0
#define DEV_NODE_NAME "422_irq_dev"     


/* IOCTL指令 */ 

// IOCTL魔数
#define GPIO_IRQ_MAGIC   'G'
#define IOCTL_GPIO_IRQ_REG   _IOW(GPIO_IRQ_MAGIC, 1, struct trans_info)
#define IOCTL_GPIO_IRQ_UNREG _IOW('G', 2, int)

/*
    调试
*/

// #define KEY_TEST

#define MIC
#define _429
#define _422
#define WD
#define IMU
#define _1553
#define FLAXRAY


#define GPIO_IRQ_NUM    20
//用枚举有什么好处？
#define MIC_IRQ_NUM         135
#define _429_IRQ_NUM        45
#define _422_IRQ_NUM        46
#define WD_IRQ_NUM          47
#define IMU_IRQ_NUM         24
#define _1553_IRQ_NUM       8
#define FLAXRAY_IRQ_NUM     52

// 中断名称
#define GPIO_IRQ_NAME    "422_irq"

#define MIC_IRQ_NAME        "mic_irq"
#define _429_IRQ_NAME       "429_irq"
#define _422_IRQ_NAME       "422_irq"
#define WD_IRQ_NAME         "wd_irq"
#define IMU_IRQ_NAME        "imu_irq"
#define _1553_IRQ_NAME      "1553_irq"
#define FLAXRAY_IRQ_NAME    "flaxray_irq"

// 保存中断号
#ifndef KEY_TEST
    // static int gpio_irq_num;
#endif

/* 设备结构体 */
struct irq_notify_dev {
    dev_t devno;
    struct cdev cdev;
    struct class *class;
    struct device *device;
    spinlock_t lock;
};

static struct irq_notify_dev g_dev;

/* 中断结构体 */
struct gpio_irq_dev {
    struct pid *user_pid_struct; // 修改这里：存指针而不是 pid_t
    pid_t user_pid; // 保存用户空间进程PID
    int gpio_num;   // GPIO编号
    char* irq_name;
    int irq_num;    // 中断编号
    int edge;
    int signal;
    uint32_t irq_cnt;

};

static struct gpio_irq_dev this_gpio;

/* 用户空间to内核传递参数结构体 */
struct trans_info {
    pid_t user_pid;
    char* irq_name;
    int gpio_num;
    int signal;
    int edge;
};

#ifndef KEY_TEST
    // static int mic_irq_num;
    // static int _429_irq_num;
    // static int _422_irq_num;
    // static int wd_irq_num;
    // static int imu_irq_num;
    // static int _1553_irq_num;
    // static int flaxray_irq_num;
    static const struct file_operations gpio_irq_fops;
#endif
static void  gpio_irq_exit( int irq_number, int gpio_num);

static unsigned int get_irq_flags(int trigger_type)
{
    switch (trigger_type) {
        case 0:
            return IRQF_TRIGGER_RISING;          // 上升沿
        case 1:
            return IRQF_TRIGGER_FALLING;         // 下降沿
        case 2:
            return IRQF_TRIGGER_RISING | IRQF_TRIGGER_FALLING; // 双边沿
        default:
            return IRQF_TRIGGER_FALLING;         // 默认下降沿
    }
}


/*
    中断回调函数
*/
#ifdef KEY_TEST
    static irqreturn_t gpio_irq_handler(int irq, void *dev_id)
    {
        unsigned long flags;
        struct task_struct *task;
        struct pid *pid_ptr = NULL;
        // 自旋锁保护，防止PID和in_use被并发修改
        spin_lock_irqsave(&g_dev.lock, flags);

        // 查找目标进程是否存在
        task = find_task_by_vpid(this_gpio.user_pid);
        if (!task) {
            dev_warn(g_dev.device, "PID%d does not exist\n", this_gpio.user_pid);
            spin_unlock_irqrestore(&g_dev.lock, flags);
            return IRQ_HANDLED;
        }

        // 1. 先根据 PID 整数（this_gpio.user_pid）获取 struct pid* 指针
        pid_ptr = find_get_pid(this_gpio.user_pid);
        if (!pid_ptr) {
            // PID 对应的进程不存在，打印警告并返回
            dev_warn(g_dev.device, "Process with PID %d does not exist, skip sending signal.\n", this_gpio.user_pid);
            return IRQ_HANDLED;
        }

        // 向用户进程发送指定信号
        kill_pid(pid_ptr, this_gpio.signal, 0);
        dev_info(g_dev.device,
                "GPIO%d(irq%d)triggered,   send signal%d to PID%d \n",
                this_gpio.gpio_num, irq,  this_gpio.signal, this_gpio.user_pid);

        spin_unlock_irqrestore(&g_dev.lock, flags);

        // 3. 释放 struct pid* 指针的引用（避免内核内存泄漏）
        put_pid(pid_ptr);

        // printk(KERN_INFO "=== RK3588 GPIO %d triggered! ===\n", GPIO_IRQ_NUM);
        return IRQ_HANDLED;
    }
#endif

#ifndef KEY_TEST
    // static irqreturn_t mic_irq_handler(int irq, void *dev_id)
    // {
        
    //     printk(KERN_INFO "=== 429 interrupt triggered! ===\n");
    //     return IRQ_HANDLED;
    // }
    // static irqreturn_t _429_irq_handler(int irq, void *dev_id)
    // {
        
    //     printk(KERN_INFO "=== 429 interrupt triggered! ===\n");
    //     return IRQ_HANDLED;
    // }
    static irqreturn_t _422_irq_handler(int irq, void *dev_id)
    {
        unsigned long flags;
        // struct task_struct *task;
        // struct pid *pid_ptr = NULL;

        
        // disable_irq_nosync(this_gpio.irq_num);
        this_gpio.irq_cnt += 1;
        // 自旋锁保护，防止PID和in_use被并发修改
        spin_lock_irqsave(&g_dev.lock, flags);

        // // 查找目标进程是否存在
        // task = find_task_by_vpid(this_gpio.user_pid);
        // if (!task) {
        //     dev_warn(g_dev.device, "PID%d does not exist\n", this_gpio.user_pid);
        //     spin_unlock_irqrestore(&g_dev.lock, flags);
        //     return IRQ_HANDLED;
        // }

        // //先根据 PID 整数（this_gpio.user_pid）获取 struct pid* 指针
        // pid_ptr = find_get_pid(this_gpio.user_pid);
        // if (!pid_ptr) {
        //     // PID 对应的进程不存在，打印警告并返回
        //     dev_warn(g_dev.device, "Process with PID %d does not exist, skip sending signal.\n", this_gpio.user_pid);
        //     return IRQ_HANDLED;
        // }
        if (this_gpio.user_pid_struct) {
            // 直接发送信号，无需 find_task_by_vpid
            kill_pid(this_gpio.user_pid_struct, this_gpio.signal, 1);
        }
        // 向用户进程发送指定信号
        // kill_pid(pid_ptr, this_gpio.signal, 1);

        // if((this_gpio.irq_cnt%100)==0)
        // dev_info(g_dev.device,
        //         "GPIO%d(irq%d)triggered,   send signal%d to PID%d, cnt = %d \n",
        //         this_gpio.gpio_num, irq,  this_gpio.signal, this_gpio.user_pid, this_gpio.irq_cnt);

        spin_unlock_irqrestore(&g_dev.lock, flags);

        // 释放 struct pid* 指针的引用（避免内核内存泄漏）
        // put_pid(pid_ptr);
        //     enable_irq(this_gpio.irq_num);
            
        // printk(KERN_INFO "=== RK3588 GPIO %d triggered! ===\n", GPIO_IRQ_NUM);
        return IRQ_HANDLED;
    }
    // static irqreturn_t wd_irq_handler(int irq, void *dev_id)
    // {
        
    //     printk(KERN_INFO "=== wd interrupt triggered! ===\n");
    //     return IRQ_HANDLED;
    // }
    // static irqreturn_t imu_irq_handler(int irq, void *dev_id)
    // {
        
    //     printk(KERN_INFO "=== imu interrupt triggered! ===\n");
    //     return IRQ_HANDLED;
    // }
    // static irqreturn_t _1553_irq_handler(int irq, void *dev_id)
    // {
        
    //     printk(KERN_INFO "=== 1553 interrupt triggered! ===\n");
    //     return IRQ_HANDLED;
    // }
    // static irqreturn_t flaxray_irq_handler(int irq, void *dev_id)
    // {
        
    //     printk(KERN_INFO "=== flaxray interrupt triggered! ===\n");
    //     return IRQ_HANDLED;
    // }
#endif


/* IOCTL命令 */
static long gpio_irq_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
{
    int ret = 0;
    struct trans_info reg_info;
    
    // unsigned long config = PIN_CONFIG_INPUT | PIN_CONFIG_PULL_DOWN;

    // 校验IOCTL魔数
    if (_IOC_TYPE(cmd) != GPIO_IRQ_MAGIC) {
        dev_err(g_dev.device, "IOCTL magic is not compatible.\n");
        return -ENOTTY;
    }

    // 校验IOCTL命令范围
    if (_IOC_NR(cmd) > 3) {
        dev_err(g_dev.device, "invalid ioctl command\n");
        return -ENOTTY;
    }

    switch (cmd) {
        case IOCTL_GPIO_IRQ_REG:
            // 1. 从用户空间读取注册信息
            if (copy_from_user(&reg_info, (void __user *)arg, sizeof(reg_info))) {
                dev_err(g_dev.device, "copy from user space failed\n");
                return -EFAULT;
            }
            this_gpio.user_pid = reg_info.user_pid;
            this_gpio.gpio_num = reg_info.gpio_num;
            this_gpio.signal = reg_info.signal;
            // this_gpio.irq_name = reg_info.irq_name; IMU_IRQ_NAME
            this_gpio.irq_name =_422_IRQ_NAME;
            // 2. 校验GPIO编号有效性
            if (this_gpio.gpio_num < 0) {
                dev_err(g_dev.device, "invalid gpio number%d\n", this_gpio.gpio_num);
                return -EINVAL;
            }

            // 6. 申请GPIO资源
            ret = gpio_request(this_gpio.gpio_num, this_gpio.irq_name);
            if (ret < 0) {
                dev_err(g_dev.device, "GPIO%d request failed %d.\n", this_gpio.gpio_num, ret);
                // kfree(node);
                return ret;
            }

            // gpio_direction_input(this_gpio.gpio_num);
            
            // gpio_set_pull(this_gpio.gpio_num, GPIO_PULL_DOWN); // RK3588专用接口，配置下拉
            // ret = gpio_set_config(dev->gpio_num, config);
            // if (ret < 0) {
            //     dev_err(dev->dev, "GPIO%d pullpush failed : %d\n", dev->gpio_num, ret);
            //     // 配置失败，无需手动释放（devm_已自动管理）
            //     return ret;
            // }

            ret = gpio_direction_output(this_gpio.gpio_num, 0); // 第二个参数=0：输出低电平
            if (ret < 0) {
                dev_err(g_dev.device, "GPIO%d set to output failed %d\n", this_gpio.gpio_num, ret);
                gpio_free(this_gpio.gpio_num);
                return ret;
            }
            // dev_info(g_dev.device, "GPIO%d output = 0\n", this_gpio.gpio_num);
            // 第一步：先配置GPIO为输入模式（中断场景必须，旧内核通用接口，无兼容性问题）
            ret = gpio_direction_input(this_gpio.gpio_num);
            if (ret < 0) {
                dev_err(g_dev.device, "GPIO%d set to input failed %d\n", this_gpio.gpio_num, ret);
                gpio_free(this_gpio.gpio_num); // 配置失败，释放GPIO
                return ret;
            }

            // 7. 获取GPIO对应的中断号
            this_gpio.irq_num = gpio_to_irq(this_gpio.gpio_num);
            if (this_gpio.irq_num < 0) {
                dev_err(g_dev.device, "GPIO%d转中断号失败\n", this_gpio.gpio_num);
                gpio_free(this_gpio.gpio_num);
                // kfree(node);
                return this_gpio.irq_num;
            }

            // 8. 获取中断标志位
            this_gpio.edge = get_irq_flags(reg_info.edge);

            // 9. 注册中断
            ret = request_irq(this_gpio.irq_num,
                              _422_irq_handler,
                              this_gpio.edge,
                              this_gpio.irq_name,
                              NULL);
            if (ret < 0) {
                dev_err(g_dev.device, "GPIO%d(irq%d) register failed! ret = %d)\n",
                        this_gpio.gpio_num, this_gpio.irq_num, ret);
                gpio_free(this_gpio.gpio_num);
                // kfree(node);
                return ret;
            }

            // 10. 填充节点信息并挂载到链表
            // spin_lock_irqsave(&g_dev.lock, flags);
            // node->gpio_num = gpio_num;
            // node->trigger_type = reg_info.trigger_type;
            // node->user_pid = reg_info.user_pid;
            // node->signal = reg_info.signal;
            // node->in_use = 1;
            // if (!list_empty(&node->list)) {
            //     list_add(&node->list, &g_dev.irq_list);
            // }
            // g_dev.gpio_count++;
            // spin_unlock_irqrestore(&g_dev.lock, flags);

            dev_info(g_dev.device,
                     "GPIO%dregist success!irq=%d | Trigger=%d | PID=%d | signal=%d\n",
                     this_gpio.gpio_num, this_gpio.irq_num, this_gpio.edge, this_gpio.user_pid, this_gpio.signal);
            break;
        
            /* TODO TODO 不完善TODO TODO*/
        case IOCTL_GPIO_IRQ_UNREG :
        
            if (copy_from_user(&this_gpio.gpio_num, (void __user *)arg, sizeof(int))) {
                dev_err(g_dev.device, "copy from user space failed\n");
                return -EFAULT;
            }
            if (this_gpio.user_pid_struct) {
                put_pid(this_gpio.user_pid_struct);
                this_gpio.user_pid_struct = NULL;
            }
                gpio_irq_exit(this_gpio.irq_num, this_gpio.gpio_num );
                dev_info(g_dev.device,"GPIO irq exit; cnt = %d \n", this_gpio.irq_cnt);

                this_gpio.irq_cnt = 0;
            break;

        default:
            dev_err(g_dev.device, "invalid ioctl command:%d\n", cmd);
            ret = -ENOTTY;
            break;
        }

        return ret;

}


static const struct file_operations gpio_irq_fops = {
    .owner          = THIS_MODULE,
    .unlocked_ioctl = gpio_irq_ioctl,
    .open           = NULL,    // 支持多进程并发打开，无需额外处理
    .release        = NULL,    // 无需额外释放每个进程的私有数据
    .llseek         = no_llseek, // 禁止lseek操作
};


// 驱动退出函数（模块卸载时执行）

static void  gpio_irq_exit( int irq_number, int gpio_num)
{

    // 释放中断
    free_irq(irq_number, NULL);

    // 释放GPIO资源
    gpio_free(gpio_num);
    dev_info(g_dev.device, "GPIO%d exit success !\n", this_gpio.gpio_num);
}

/* 驱动初始化，完成设备注册的功能 */
static int __init SysInit(void)
{
    int ret;

    // 1. 初始化驱动私有数据
    memset(&g_dev, 0, sizeof(struct irq_notify_dev));
    spin_lock_init(&g_dev.lock);


    // 2. 分配设备号
    ret = alloc_chrdev_region(&g_dev.devno, DEV_MINOR, 1, DEV_NAME);
    if (ret < 0) {
        dev_err(NULL, "allocate device num failed, ret = %d\n", ret);
        return ret;
    }
    dev_info(NULL, "allocate device num success,major=%d,minor=%d\n",
             MAJOR(g_dev.devno), MINOR(g_dev.devno));

    // 3. 初始化并添加字符设备
    cdev_init(&g_dev.cdev, &gpio_irq_fops);
    g_dev.cdev.owner = THIS_MODULE;
    ret = cdev_add(&g_dev.cdev, g_dev.devno, 1);
    if (ret < 0) {
        dev_err(NULL, "cdev add failed  ret = %d\n", ret);
        unregister_chrdev_region(g_dev.devno, 1);
        return ret;
    }

    // 4. 创建设备类
    g_dev.class = class_create(THIS_MODULE, DEV_NAME "_class");
    if (IS_ERR(g_dev.class)) {
        dev_err(NULL, "create class failed\n");
        ret = PTR_ERR(g_dev.class);
        cdev_del(&g_dev.cdev);
        unregister_chrdev_region(g_dev.devno, 1);
        return ret;
    }

    // 5. 创建设备节点
    g_dev.device = device_create(g_dev.class,
                                     NULL,
                                     g_dev.devno,
                                     NULL,
                                     DEV_NODE_NAME);
    if (IS_ERR(g_dev.device)) {
        dev_err(NULL, "create device node failed\n");
        ret = PTR_ERR(g_dev.device);
        class_destroy(g_dev.class);
        cdev_del(&g_dev.cdev);
        unregister_chrdev_region(g_dev.devno, 1);
        return ret;
    }
    
    // dev_info(NULL, "GPIO中断管理驱动（%s）初始化成功，设备节点：/dev/%s\n",
    //          DRV_VERSION, DEV_NODE_NAME);
    return 0;
}

/* 驱动退出，完成设备注销功能 */
static void __exit SysExit(void)
{

    // 销毁设备节点、删除cdev、释放设备号
    device_destroy(g_dev.class, g_dev.devno);
    class_destroy(g_dev.class);
    cdev_del(&g_dev.cdev);
    unregister_chrdev_region(g_dev.devno, 1);
    dev_info(g_dev.device, "exit success.\n");
}


// 声明模块入口/出口函数
module_init(SysInit);
module_exit(SysExit);

// 模块信息（必须，否则编译警告）
MODULE_LICENSE("GPL"); // 遵循GPL协议
MODULE_AUTHOR("GaoChao");
MODULE_DESCRIPTION("GWG3588 GPIO Falling Edge IRQ Driver");
MODULE_VERSION("1.0");