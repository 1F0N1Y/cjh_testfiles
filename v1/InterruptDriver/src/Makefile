#driver module
SDK_ROOT_PATH := /home/tronlong/RK3588/rk3588_linux_release
CROSS_COMPILE := $(SDK_ROOT_PATH)/prebuilts/gcc/linux-x86/aarch64/gcc-arm-10.3-2021.07-x86_64-aarch64-none-linux-gnu/bin/aarch64-none-linux-gnu-

KERNELDIR := /home/tronlong/RK3588/rk3588_linux_release/kernel
CURRENT_PATH := $(shell pwd)

obj-m := 422_irq_drv.o

EXTRA_CFLAGS += -Wall
build: kernel_modules

kernel_modules:
	$(MAKE) -C $(KERNELDIR) M=$(CURRENT_PATH) ARCH=arm64 CROSS_COMPILE=$(CROSS_COMPILE) modules

clean:
	$(MAKE) -C $(KERNELDIR) M=$(CURRENT_PATH) ARCH=arm64 CROSS_COMPILE=$(CROSS_COMPILE) clean
	rm -f *.mod.c *.mod.o *.o *.ko *.symvers *.order


#