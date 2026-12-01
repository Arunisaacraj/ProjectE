# Project E - Processes and Multitasking

This repository contains a from-scratch 16-bit x86 operating system implementing
timer preemption, an eight-entry process table, round-robin scheduling,
segmented memory isolation, background execution, process termination,
process blocking, and a small interactive shell.

## Build

Requires Linux, `bcc`, `as86`, `ld86`, and `qemu-system-i386`.

```sh
make
```

## Run

```sh
make run
```

For a direct emulator command:

```sh
qemu-system-i386 -fda floppya.img -boot a
```

## Verify

The shell starts automatically. Available commands:

- `help` - list commands
- `dir` - list files on the floppy
- `number` - start the Number test process
- `letter` - start the Letter test process
- `tstpr2` - start a short process that prints and terminates
- `exec filename` - start a foreground/background blocking process
- `kill 1` through `kill 7` - forcibly terminate a process
- `cls` - print separator lines