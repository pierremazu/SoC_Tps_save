#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>

#define GPIO1_BASE      x
#define GPIO1_SPAN      0x00001000

#define GPIO_SWPORTA_DR     0x00 // registre de données
#define GPIO_SWPORTA_DDR    0x04 // registre de directions

#define LED_PIN        24

int main(void){
    int fd;
    void *virtual_base;
    volatile uint32_t *gpio_dr; 
    volatile uint32_t *gpio_ddr;

    fd = open("/dev/mem", O_RDWR | O_SYNC);

    if (fd < 0){
        perror("Erreur à l'ouverture");
        return EXIT_FAILURE;
    }

    virtual_base = mmap(NULL, GPIO1_SPAN, PROT_READ | PROT_WRITE, MAP_SHARED, fd, GPIO1_BASE);

    //calculs pointeurs vers registres de données et directions
    gpio_dr  = (volatile uint32_t *)((uint8_t *)virtual_base + GPIO_SWPORTA_DR);
    gpio_ddr = (volatile uint32_t *)((uint8_t *)virtual_base + GPIO_SWPORTA_DDR);

    *gpio_ddr |= (1U << LED_PIN); //configuration broche sortie (bit à 1 dans DDR)

    printf("Clignotement de la LED sur GPIO1 (broche %d)\n", LED_PIN);

    while (1) {
        *gpio_dr |= (1U << LED_PIN);   // Allumer la LED (bit à 1)
        usleep(500000);                // Pause de 500 ms

        *gpio_dr &= ~(1U << LED_PIN);  // Éteindre la LED (bit à 0)
        usleep(500000);                // Pause de 500 ms
    }

    munmap(virtual_base, GPIO1_SPAN);
    close(fd);

    return EXIT_SUCCESS;
}