#include <stdio.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <unistd.h>

#define GPIO_ON  1
#define GPIO_OFF 0

int main(void)
{
    int fd = open("/dev/mygpio", O_RDWR);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    printf("Turning GPIO ON\n");
    ioctl(fd, GPIO_ON);

    sleep(2);

    printf("Turning GPIO OFF\n");
    ioctl(fd, GPIO_OFF);

    close(fd);
    return 0;
}
