# Eighty Eighty Emulator

An adjustable emulator and environment for running 8080 binaries.

## Scope

EEEm aims to be fully replicate the behavior (including bugs) of
the original 8080 as close as possible, and to be a kind of generic
virtual machine that focuses only on the chip itself and can be further
specialized to emulate any system based on the 8080.

As an example, you should be able to attach a virtual bus and
peripherals just by sharing the main memory with and/or forwarding
pins to this virtual bus.

You should be able also to run this emulator as a service on
a host machine, while forwarding its output to the host's terminal
emulator.

## How to use

The CLI program to this project is `eeem`, capable of:
- Disassembling binary images (-d flag)
- Displaying live memory dumps
- Simulation pausing with CTRL-C, watching values and instructions,
and stepping the simulation
- Adjusting clock speed
among other things.
`eeem` is planned to include a graphical interface display.

## License

GPL-3.0-or-later

This program comes with ABSOLUTELY NO WARRANTY; for details see the
LICENSE file in the project root.
