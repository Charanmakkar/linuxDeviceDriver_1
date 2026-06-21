# Linux Device Driver 1

This project is a simple Linux kernel module that creates a proc entry at `/proc/Charan_driver` and returns the text `Ack!!` when the file is read.

## Project Overview

The module demonstrates the basics of:
- writing a kernel module,
- registering a proc filesystem entry,
- implementing a read callback,
- loading and unloading the driver with `insmod` / `rmmod`.

## Files

- `ldd.c` — the kernel module source code.
- `Makefile` — builds the kernel object (`.ko`) file.
- `README.md` — setup and usage instructions.

## Requirements

To build and run this project, you need:
- a Linux machine or Raspberry Pi,
- Linux kernel headers for your running kernel,
- `make` and a compiler toolchain,
- root privileges for loading the module.

You can check your kernel version with:

```bash
uname -r
```

## Build the Module

From the project directory, run:

```bash
make
```

This will generate the module file:

```bash
ldd.ko
```

## Load the Module

Use `sudo` to insert the module into the kernel:

```bash
sudo insmod ldd.ko
```

You can confirm that the driver is loaded with:

```bash
lsmod | grep ldd
```

## Read the Proc Entry

The driver creates the file:

```bash
/proc/Charan_driver
```

Read it using:

```bash
cat /proc/Charan_driver
```

Expected output:

```text
Ack!!
```

## Remove the Module

To unload the driver:

```bash
sudo rmmod ldd
```

## Clean Build Files

To remove generated files:

```bash
make clean
```

## Useful Debugging Command

If you want to check kernel log messages:

```bash
sudo dmesg | tail -20
```

## Reference

The project was inspired by a beginner-friendly Linux device driver tutorial:

- _inpyjama_ 5-hour video: https://www.youtube.com/watch?v=iSiyDHobXHA

> Note: This setup is commonly used on a Raspberry Pi over SSH with VS Code Remote Connect.


