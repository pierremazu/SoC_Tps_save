obj-m := module_led_timer.o
module-objs := module_led_timer.o
KERNEL_SOURCE = /home/tp-soc-fgpa/Documents/emb/linux-socfpga
CROSS_COMPILE ?= arm-linux-gnueabihf-
CFLAGS_MODULE=-fno-pic

all :
	make -C $(KERNEL_SOURCE) ARCH=arm M=$(PWD) modules
clean :
	make -C $(KERNEL_SOURCE) ARCH=arm M=$(PWD) clean
install :
	make  ^h^rC $(KERNEL_SOURCE) ARCH=arm M=$(PWD) modules install
