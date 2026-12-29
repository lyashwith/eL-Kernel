<div align="center">
<table align="center">
<tr>
<td align="center" valign="middle">
<img src="https://raw.githubusercontent.com/lyashwith/eL-Kernel/main/images/eL-KernelLogo.png" width="200" />
</td>
<td align="center" valign="middle">
<h1>eL Kernel</h1>
</td>
</tr>
</table>
</div>

**A hobby operating system kernel written in C for x86-64 architecture.**

eL-Kernel is a learning-oriented kernel development project built using C and the [Limine](https://github.com/limine-bootloader/limine) bootloader. The project focuses on understanding low-level system programming, kernel development, framebuffer graphics and operating system fundamentals.

## Current Progress

### Latest Boot (QEMU · Flanterm + PS/2 Keyboard + Boot Art)

Limine boot menu (`eL Kernel`) and kernel running inside QEMU:

![Limine Boot Menu showing eL Kernel](images/Screenshot%202026-12-28%20210240.png)

![eL-Kernel running in QEMU with Flanterm and boot art](images/Screenshot%202026-12-28%20211230.png)

**Boot configuration:** x86-64 · Limine 12.10.0 · 1280 × 800 framebuffer (QEMU)

### First successful boot (v0.1.0)

Successfully booting inside Oracle VirtualBox using the Limine bootloader.

![eL-Kernel running in Oracle VirtualBox](/images/Screenshot%202026-11-15%20180027.png)

![eL-Kernel running in Oracle VirtualBox](images/vbelkernel.png)

**Boot configuration:** x86-64 · UEFI · 1024 × 768 framebuffer

## Features

- **64-bit kernel:** Built for the x86-64 architecture.
- **Limine bootloader:** Uses the Limine boot protocol.
- **Framebuffer support:** Initializes and accesses the framebuffer provided by Limine.
- **Flanterm terminal:** Uses [mintsuki/flanterm](https://github.com/mintsuki/flanterm) via `terminal.c` for ANSI/VT100 framebuffer text rendering, scrolling, and backspace (`\b`).
- **PS/2 keyboard input:** Polling PS/2 keyboard driver (`inb`/`outb`) with Set 1 scancode translation and Shift support.
- **`kprintf`:** A custom formatted output function with `%*s` width padding support.
- **`kscanf`:** Line input reading into a buffer (`size_t kscanf(char *buffer, size_t size)`) with echo, backspace (`\b`), and length bounds, plus `lstrcomp` string comparison in `kprintf.c`.
- **Buffers:** Static character buffer (`small_char_buffer`, 128 bytes) and heap array (`heap`, 4096 bytes) in `buffer.c`/`buffer.h`.
- **Basic input loop:** Interactive command loop in `main.c` supporting `clear` (calls `clear_screen()`) and `break` (halts), echoing other input.
- **Boot art:** Custom ASCII boot banner (`boot_art.c`).

### Supported `kprintf` format specifiers

| Specifier | Description |
|---|---|
| `%c` | Character |
| `%s` | String (supports `%*s` width padding) |
| `%d` | Signed integer |
| `%u` | Unsigned integer |
| `%x` | Hexadecimal |
| `%%` | Literal percent sign |

## Project Structure

```text
eL-Kernel/
├── images/
│   ├── eL-KernelLogo.png
│   ├── Screenshot 2026-11-15 180027.png
│   ├── Screenshot 2026-12-28 210240.png
│   ├── Screenshot 2026-12-28 211230.png
│   └── vbelkernel.png
├── kernel/
│   ├── linker-scripts/
│   ├── src/
│   │   ├── flanterm/
│   │   ├── boot_art.c
│   │   ├── boot_art.h
│   │   ├── buffer.c
│   │   ├── buffer.h
│   │   ├── io.h
│   │   ├── keyboard.c
│   │   ├── keyboard.h
│   │   ├── kprintf.c
│   │   ├── kprintf.h
│   │   ├── main.c
│   │   ├── memory.c
│   │   ├── memory.h
│   │   ├── shell.c
│   │   ├── terminal.c
│   │   └── terminal.h
│   ├── GNUmakefile
│   └── get-deps
├── GNUmakefile
├── LICENSE
├── limine.conf
└── README.md
```

## Development Environment

The project is currently developed and tested using:

- Windows 11
- MSYS2 UCRT64
- GCC x86_64-elf cross-compiler
- GNU Make
- QEMU & Oracle VirtualBox
- Limine bootloader

## Building

Clone the repository:

```bash
git clone https://github.com/lyashwith/eL-Kernel.git
cd eL-Kernel
```

Run the build from an environment with the required cross-compilation toolchain and dependencies installed:

```bash
make all TOOLCHAIN_PREFIX=x86_64-elf-
```
notes to see(its for me to remember)
```bash
cd /c/OSDev/eL-Kernel
make all TOOLCHAIN_PREFIX=x86_64-elf-
```
```bash
qemu-system-x86_64 -cdrom eL-Kernel-x86_64.iso -boot d -M q35 -m 2G
```

The build produces:

```text
eL-Kernel-x86_64.iso
```

You can test it directly in QEMU:

```bash
make run-bios TOOLCHAIN_PREFIX=x86_64-elf- QEMU_DEVICES=   # BIOS
make run TOOLCHAIN_PREFIX=x86_64-elf- QEMU_DEVICES=        # UEFI
```

Or attach `eL-Kernel-x86_64.iso` to a virtual machine in Oracle VirtualBox.

## Testing

The kernel has successfully booted in QEMU and Oracle VirtualBox with:

- BIOS & UEFI boot tested
- 64-bit execution
- 1280 × 800 (QEMU) and 1024 × 768 (VirtualBox) framebuffers
- Flanterm terminal output
- PS/2 keyboard input

## Roadmap

- [x] Initial Limine integration
- [x] 64-bit kernel boot
- [x] Framebuffer initialization
- [x] Basic framebuffer terminal
- [x] Custom `kprintf` implementation
- [x] Add PS/2 keyboard input
- [x] Upgrade terminal to Flanterm
- [x] Add `kscanf` / line input
- [ ] Build a basic kernel shell (`help`, `clear`, `about`)
- [ ] Explore interrupt and CPU exception handling
- [ ] Develop memory management
- [ ] Expand kernel functionality

## Project Goals

The goal of eL-Kernel is to learn and experiment with operating system development from the ground up, gradually implementing the fundamental components of a kernel.

This is an ongoing educational hobby project. Features and architecture may change as development progresses.


<a href="https://github.com/lyashwith"> <img src="https://avatars.githubusercontent.com/u/313887780?s=100" alt="GitHub Logo" width="50"> </a>

## License

Refer to the repository's license file for licensing information.