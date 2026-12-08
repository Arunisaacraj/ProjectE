# Project E - Processes and Multitasking

This repository contains a from-scratch 16-bit x86 operating system implementing
timer preemption, an eight-entry process table, round-robin scheduling,
segmented memory isolation, background execution, process termination,
process blocking, and a small interactive shell.

## Build

Requires Linux, `bcc`, and `as86`/`ld86`.

```sh
sh compileOS.sh
```

## Run

Open the course-provided `simulator.jar` and load `floppya.img` as the boot
floppy. The build script creates the image; the simulator runs it.

## Verify

The shell starts automatically. Available commands:

- `help` - list commands
- `dir` - list files on the floppy
- `number` - start the Number test process
- `letter` - start the Letter test process
- `tstpr2` - start a short process that prints and terminates
- `exec filename` - start a process and wait for it to terminate
- `kill 1` through `kill 7` - forcibly terminate a process
- `cls` - print separator lines