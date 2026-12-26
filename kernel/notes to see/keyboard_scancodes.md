# eL-Kernel — Keyboard Scancode Reference

Based on `kernel/src/keyboard.c`, revision
`5d9a2b681305d1b31024c7468a95182542c00c5a`.

## Hardware ports

| Constant          | Value  | Purpose                |
|-------------------|--------|------------------------|
| `PS2_DATA_PORT`   | `0x60` | Read keyboard scancode |
| `PS2_STATUS_PORT` | `0x64` | Read controller status |

`inb()` is provided by `io.h`. Status bit `0x01` means data is
available; bit `0x20` indicates mouse data.

## Modifier constants

| Constant                  | Scancode |
|---------------------------|----------|
| `SCANCODE_LSHIFT_PRESS`   | `0x2A`   |
| `SCANCODE_RSHIFT_PRESS`   | `0x36`   |
| `SCANCODE_LSHIFT_RELEASE` | `0xAA`   |
| `SCANCODE_RSHIFT_RELEASE` | `0xB6`   |
| `SCANCODE_EXTENDED`       | `0xE0`   |

## Character lookup tables

| Scancode | Normal                                                                                                                                                                                                                | Shift            |
|----------|-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|------------------|
| `0x02`   | 1                                                                                                                                                                                                                     | !                |
| `0x03`   | 2                                                                                                                                                                                                                     | @                |
| `0x04`   | 3                                                                                                                                                                                                                     | \#               |
| `0x05`   | 4                                                                                                                                                                                                                     | \$               |
| `0x06`   | 5                                                                                                                                                                                                                     | %                |
| `0x07`   | 6                                                                                                                                                                                                                     | ^                |
| `0x08`   | 7                                                                                                                                                                                                                     | &                |
| `0x09`   | 8                                                                                                                                                                                                                     | \*               |
| `0x0A`   | 9                                                                                                                                                                                                                     | (                |
| `0x0B`   | 0                                                                                                                                                                                                                     | )                |
| `0x0C`   | \-                                                                                                                                                                                                                    | \_               |
| `0x0D`   | =                                                                                                                                                                                                                     | \+               |
| `0x0E`   | Backspace (`\b`)                                                                                                                                                                                                      | Backspace (`\b`) |
| `0x0F`   | Tab (`\t`)                                                                                                                                                                                                            | Tab (`\t`)       |
| `0x10`   | q                                                                                                                                                                                                                     | Q                |
| `0x11`   | w                                                                                                                                                                                                                     | W                |
| `0x12`   | e                                                                                                                                                                                                                     | E                |
| `0x13`   | r                                                                                                                                                                                                                     | R                |
| `0x14`   | t                                                                                                                                                                                                                     | T                |
| `0x15`   | y                                                                                                                                                                                                                     | Y                |
| `0x16`   | u                                                                                                                                                                                                                     | U                |
| `0x17`   | i                                                                                                                                                                                                                     | I                |
| `0x18`   | o                                                                                                                                                                                                                     | O                |
| `0x19`   | p                                                                                                                                                                                                                     | P                |
| `0x1A`   | \[                                                                                                                                                                                                                    | {                |
| `0x1B`   | \]                                                                                                                                                                                                                    | }                |
| `0x1C`   | Enter (`\n`)                                                                                                                                                                                                          | Enter (`\n`)     |
| `0x1E`   | a                                                                                                                                                                                                                     | A                |
| `0x1F`   | s                                                                                                                                                                                                                     | S                |
| `0x20`   | d                                                                                                                                                                                                                     | D                |
| `0x21`   | f                                                                                                                                                                                                                     | F                |
| `0x22`   | g                                                                                                                                                                                                                     | G                |
| `0x23`   | h                                                                                                                                                                                                                     | H                |
| `0x24`   | j                                                                                                                                                                                                                     | J                |
| `0x25`   | k                                                                                                                                                                                                                     | K                |
| `0x26`   | l                                                                                                                                                                                                                     | L                |
| `0x27`   | ;                                                                                                                                                                                                                     | :                |
| `0x28`   | ’                                                                                                                                                                                                                     | ”                |
| `0x29`   | `| ~ | |`0x2B`| Backslash | Pipe | |`0x2C`| z | Z | |`0x2D`| x | X | |`0x2E`| c | C | |`0x2F`| v | V | |`0x30`| b | B | |`0x31`| n | N | |`0x32`| m | M | |`0x33`| , | < | |`0x34`| . | > | |`0x35`| / | ? | |`0x39\` | Space            |

## How `keyboard_getchar()` works

1.  Read the status port with `inb(PS2_STATUS_PORT)`.
2.  Wait if the output buffer is empty or contains mouse data.
3.  Read the scancode with `inb(PS2_DATA_PORT)`.
4.  If the byte is `0xE0`, set `extended_key` and ignore the next byte.
5.  Set or clear `shift_pressed` for Shift press/release.
6.  Ignore other release codes (`scancode & 0x80`).
7.  Choose `scancode_shift` or `scancode_normal`.
8.  Return the character if it is not `'\0'`.

## Examples

- `0x1E` → `a`; with Shift → `A`.
- `0x2A`, `0x1E`, `0xAA` → uppercase `A`.
- `0x02` → `1`; with Shift → `!`.
- `0x1C` → newline.
- `0x0E` → backspace.

## Current limitations

- Caps Lock is not implemented.
- Arrow keys and other extended keys are ignored.
- Function keys and Escape are not mapped.
- Both Shift keys share one Boolean; releasing either clears it even if
  the other remains held.
- This is a blocking polling function, not an interrupt-driven keyboard
  driver.
