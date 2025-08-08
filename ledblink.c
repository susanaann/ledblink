#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <stdio.h>

#define GPIO "529" // GPIO17 = Pin 11 on Pi3

void gpio_export() {
    int fd = open("/sys/class/gpio/export", O_WRONLY);
    if (fd < 0) return;
    write(fd, GPIO, strlen(GPIO));
    close(fd);
}

void gpio_direction() {
    char path[50];
    snprintf(path, sizeof(path), "/sys/class/gpio/gpio%s/direction", GPIO);
    int fd = open(path, O_WRONLY);
    if (fd < 0) return;
    write(fd, "out", 3);
    close(fd);
}

void gpio_write(int value) {
    char path[50];
    snprintf(path, sizeof(path), "/sys/class/gpio/gpio%s/value", GPIO);
    int fd = open(path, O_WRONLY);
    if (fd < 0) return;
    if (value)
        write(fd, "1", 1);
    else
        write(fd, "0", 1);
    close(fd);
}

int main() {
    gpio_export();
    sleep(1);  // Allow time for export
    gpio_direction();

    printf("UPDATED FEATURE!!!\n");

    while (1) {
        // Blink 3 times
        for (int i = 0; i < 3; i++) {
            gpio_write(1);
            usleep(500000); // 0.5 sec ON
            gpio_write(0);
            usleep(500000); // 0.5 sec OFF
        }

        // Then turn OFF for 3 seconds
        gpio_write(0);
        sleep(3);
    }
    return 0;
}

