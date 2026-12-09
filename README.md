# Project E - Processes and Multitasking

Author: Arun Isaac Raj

This project implements timer preemption, eight process slots, round-robin scheduling, segmented memory, background execution, process termination, process blocking, and an interactive shell.

The kernel switches both `DS` and `ES` while accessing kernel data so BIOS disk reads target the kernel segment. File-directory scratch data lives in kernel globals, and program loading reads into the kernel buffer before copying into a process segment. `waitProcess()` blocks the caller until the target process terminates.

The shell and test programs identify Arun Isaac Raj in their source headers, as does `userlib.asm`. `shell.c`, `number.c`, `letter.c`, and `tstpr2.c` enable interrupts at the beginning of `main()`.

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

Build the boot image with `sh compileOS.sh`, then run `java -jar simulator.jar` and boot `floppya.img`.

In the shell:

- `dir` should list `shell`, `number`, `letter`, and `tstpr2`.
- `exec tstpr2` should print its message, terminate, and only then return to the next shell prompt.
- `number`, `letter`, and `tstpr2` launch the corresponding processes in the background.
- `kill 1` through `kill 7` terminate process slots.
- `help` lists shell commands, and `cls` prints separator lines.
