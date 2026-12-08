#include <linux/module.h>
#include <linux/kernel.h> // Pour KERN INFO
#include <linux/init.h> 
#include <linux/io.h>
_LINUX_STDDEF_H

MODULE_DESCRIPTION("allume led module");
MODULE_AUTHOR("Pierre Ficheux , Smile");
MODULE_LICENSE("GPL");

void __iomem *base_addr;

static int __init led_init( void ) {
    u32 val;

    base_addr = ioremap(0xFF709000, 0x1000);
    if (!base_addr) {
        printk(KERN_ERR "Erreur mapping mémoire\n");
        return -ENOMEM;
    }

	printk(KERN_INFO "Le module est chargé, allumage de la led\n");

    val = ioread32(base_addr + 0x04);  
    iowrite32(val | (1U << 24), base_addr + 0x04);

    val = ioread32(base_addr + 0x00);  
    iowrite32(val | (1U << 24), base_addr + 0x00);

    return 0;
}

static void __exit led_exit(void) {
    u32 val;
    if (base_addr){
        val = ioread32(base_addr + 0x00);
        iowrite32(val & ~(1U << 24), base_addr + 0x00);

        iounmap(base_addr);
    }
	printk(KERN_INFO "Le module est déchargé, Adieu, Led !\n");

}

module_init(led_init);
module_exit(led_exit);

