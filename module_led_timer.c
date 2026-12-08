#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/io.h>
#include <linux/timer.h>
#include <linux/jiffies.h>

MODULE_DESCRIPTION("Allume LED timer module");
MODULE_AUTHOR("Pierre Ce gars, Smile");
MODULE_LICENSE("GPL"); // "GPL" évite le flag "tainted kernel"

#define GPIO1_BASE          0xFF709000
#define GPIO1_SPAN          0x00001000

#define GPIO_SWPORTA_DR     0x00 // Registre de données
#define GPIO_SWPORTA_DDR    0x04 // Registre de direction

#define LED_PIN             24
#define BLINK_DELAY_MS      1000 // 1 seconde (ou 5000 pour 5s)

struct led_struct {
    u32 reg_led;
    void __iomem *base_addr;
    struct timer_list mon_timer;
};

static struct led_struct my_struct;

/* Fonction appelée à chaque expiration du timer */
static void timer_func(struct timer_list *t) {
    struct led_struct *dev = timer_container_of(dev, t, mon_timer);
    u32 val;

    /* Lecture et basculement (XOR) de l'état de la LED */
    val = ioread32(dev->base_addr + GPIO_SWPORTA_DR);
    val ^= (1U << LED_PIN);
    iowrite32(val, dev->base_addr + GPIO_SWPORTA_DR);

    dev->reg_led = val;
    pr_info("click (LED %s)\n", (val & (1U << LED_PIN)) ? "ON" : "OFF");

    /* Réarmement du timer pour le prochain cycle */
    mod_timer(&dev->mon_timer, jiffies + msecs_to_jiffies(BLINK_DELAY_MS));
}

static int __init led_init(void) {
    u32 val;

    /* 1. Mapping mémoire en premier */
    my_struct.base_addr = ioremap(GPIO1_BASE, GPIO1_SPAN);
    if (!my_struct.base_addr) {
        pr_err("Erreur mapping mémoire\n");
        return -ENOMEM;
    }

    /* 2. Configuration de la broche en sortie (DDR) */
    val = ioread32(my_struct.base_addr + GPIO_SWPORTA_DDR);
    iowrite32(val | (1U << LED_PIN), my_struct.base_addr + GPIO_SWPORTA_DDR);

    /* Sauvegarde de l'état initial */
    my_struct.reg_led = ioread32(my_struct.base_addr + GPIO_SWPORTA_DR);

    /* 3. Initialisation et démarrage du timer */
    timer_setup(&my_struct.mon_timer, timer_func, 0);
    mod_timer(&my_struct.mon_timer, jiffies + msecs_to_jiffies(BLINK_DELAY_MS));

    pr_info("Module chargé, clignotement démarré\n");
    return 0;
}

static void __exit led_exit(void)
{
    u32 val;

    /* 1. TOUJOURS arrêter le timer avant de libérer la mémoire */
    timer_delete_sync(&my_struct.mon_timer);

    /* 2. Éteindre la LED et libérer le mapping mémoire */
    if (my_struct.base_addr) {
        val = ioread32(my_struct.base_addr + GPIO_SWPORTA_DR);
        iowrite32(val & ~(1U << LED_PIN), my_struct.base_addr + GPIO_SWPORTA_DR);

        iounmap(my_struct.base_addr);
    }

    pr_info("Module déchargé, adieu LED !\n");
}

module_init(led_init);
module_exit(led_exit);
