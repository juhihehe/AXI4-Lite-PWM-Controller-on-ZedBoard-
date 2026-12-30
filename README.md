# AXI4-Lite PWM Controller on ZedBoard (Zynq-7000)

A custom PWM peripheral written in Verilog, connected to the ARM Cortex-A9 over AXI4-Lite, with an interrupt at the end of each PWM period and a bare-metal C application.

## Architecture

```
ARM Cortex-A9 (PS) --AXI4-Lite--> SmartConnect --> axi_pwm (PL)
        ^                                            |  registers -> pwm_core -> 8 LEDs
        +------------------ irq (IRQ_F2P[0]) --------+
```

## Register map (base address 0x43C00000)

| Offset | Register | Description |
|---|---|---|
| 0x00 | CTRL | bit 0: enable, bit 1: interrupt enable |
| 0x04 | PERIOD | PWM period in clock cycles |
| 0x08 | DUTY | high time in clock cycles |
| 0x0C | STATUS | bit 0: period done, write 1 to clear |

The PL clock is 50 MHz. The application uses PERIOD = 100000 (2 ms) and DUTY = 25000 (25% duty cycle).

## Repository layout

| Folder | Contents |
|---|---|
| `rtl/` | `pwm_core.v` and the AXI4-Lite wrapper |
| `tb/` | SystemVerilog testbench for `pwm_core` |
| `constraints/` | LED pin constraints |
| `scripts/` | Tcl export of the block design |
| `sw/` | Bare-metal C application with the interrupt handler |

The AXI4-Lite handshake logic is based on the Vivado peripheral template. The PWM core, register connections, STATUS flag and interrupt logic were added to it.

## Verification

The `pwm_core` testbench is self-checking and covers:

- normal duty cycle
- duty = 0
- duty greater than period
- period = 0
- disabled state

## Tools

Vivado 2024.2, Vitis Embedded 2024.2, ZedBoard
