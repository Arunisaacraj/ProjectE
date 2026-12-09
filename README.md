# Project E - Processes and Multitasking

Author: Arun Isaac Raj

This project implements timer preemption, eight process slots, round-robin scheduling, segmented memory, background execution, process termination, process blocking, and an interactive shell.

## Build

On Linux Mint, run:

```sh
sh compileOS.sh
```

The build requires `bcc`, `as86`, `ld86`, `nasm`, and `gcc`.

## Run

Open `floppya.img` in the course Java simulator and start the machine.

```sh
java -jar simulator.jar
```

## Verify

- `help` lists shell commands.
- `dir` lists floppy files.
- `number` starts the Number test process.
- `letter` starts the Letter test process.
- `tstpr2` prints a message and terminates.
- `exec filename` starts a process and waits for it to terminate.
- `kill 1` through `kill 7` terminate process slots.
- `cls` prints separator lines.
