# Linux GPIO Character Device Driver

## Overview
This project implements a Linux kernel character device driver written in C.
The driver creates a device node under `/dev` and exposes a control interface
to user space using `ioctl()`.

A user-space C application is provided to test communication with the driver.

## Project Structure
linux-gpio-driver/
├── driver/ # Linux kernel module (character device)
├── user/ # User-space test application


## Build Kernel Module
```bash
cd driver
make
sudo insmod gpio.ko

##Test Driver
cd user
gcc test_gpio.c -o test_gpio
sudo ./test_gpio
dmesg | tail

##Features

Linux kernel module (character device)

ioctl-based user–kernel communication

Tested on Linux 6.x kernel

##Technologies

C

Linux Kernel Modules

ioctl

Character Devices
