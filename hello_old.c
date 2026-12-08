#include <unistd.h>
#include <fcntl.h> 

int main(){
    int fd = open("/sys/class/leds/hps_led0/brightness", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    const char buf0[] = "0";
    const char buf1[] = "1";
    while (1) {
        sleep(1);
        write(fd,buf0,1);
        sleep(1);
        write(fd,buf1,1);
    }
}