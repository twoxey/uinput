#include <fcntl.h>
#include <linux/uinput.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>

void emit(int fd, int type, int code, int val) {
    struct input_event ie;

    ie.type = type;
    ie.code = code;
    ie.value = val;
    ie.time.tv_sec = 0;
    ie.time.tv_usec = 0;

    write(fd, &ie, sizeof(ie));
}

int main(void) {
    struct uinput_setup usetup = {0};
    int i = 50;

    int fd = open("/dev/uinput", O_WRONLY|O_NONBLOCK);
    if (fd < 0) {
        fprintf(stderr, "Error: failed to open '/dev/uinput': %s\n", strerror(errno));
    }

    ioctl(fd, UI_SET_EVBIT, EV_KEY);
    ioctl(fd, UI_SET_KEYBIT, BTN_LEFT);

    ioctl(fd, UI_SET_EVBIT, EV_REL);
    ioctl(fd, UI_SET_RELBIT, REL_X);
    ioctl(fd, UI_SET_RELBIT, REL_Y);

    usetup.id.bustype = BUS_USB;
    usetup.id.vendor = 0x1234;
    usetup.id.product = 0x5678;
    static const char device_name[] = "Example device";
    memcpy(usetup.name, device_name, sizeof(device_name));

    ioctl(fd, UI_DEV_SETUP, &usetup);
    ioctl(fd, UI_DEV_CREATE);

    sleep(1);

    while (i--) {
        emit(fd, EV_REL, REL_X, 5);
        emit(fd, EV_REL, REL_Y, 5);
        emit(fd, EV_SYN, SYN_REPORT, 0);
        usleep(15000);
    }

    sleep(1);

    ioctl(fd, UI_DEV_DESTROY);
    close(fd);

    return 0;
}
