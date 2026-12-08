#include <linux/module.h>
#include <linux/kernel.h> // Pour KERN INFO
#include <linux/init.h> 

MODULE_DESCRIPTION("allume led module");
MODULE_AUTHOR("Pierre Ficheux , Smile");
MODULE_LICENSE("GPL");

static int __init led_init( void ) {
	  printk(KERN_INFO "Le module est monté, allumage de la led\n");

	    return 0;
}

static void __exit led_exit(void) {
	  printk(KERN_INFO "Le module est démonté, Adieu, Led !\n");
}

module_init(led_init);
module_exit(led_exit);

