# Keyboard Scancode Cheat Sheet (x86 / PS/2)

Quick reference for eL-Kernel keyboard development.

## 1. What is a scancode?

A scancode is a raw numeric code representing a keyboard event. It is not an ASCII character. The keyboard driver converts it into a character or action.This is an ai generated markdown for my eference for working in this project.

> This guide uses PS/2 Scancode Set 1 (translated mode). Other scancode sets use different values.

## 2. Reading keyboard input

| Port | Purpose |
|---|---|
| `0x60` | Keyboard controller data |
| `0x64` | Keyboard controller status/command |

In your driver, read the data port to obtain the scancode after the controller indicates data is available.

## 3. Common keys (hexadecimal)

### Letters

| Key | Scancode | Key | Scancode |
|---|---:|---|---:|
| A | `0x1E` | N | `0x31` |
| B | `0x30` | O | `0x18` |
| C | `0x2E` | P | `0x19` |
| D | `0x20` | Q | `0x10` |
| E | `0x12` | R | `0x13` |
| F | `0x21` | S | `0x1F` |
| G | `0x22` | T | `0x14` |
| H | `0x23` | U | `0x16` |
| I | `0x17` | V | `0x2F` |
| J | `0x24` | W | `0x11` |
| K | `0x25` | X | `0x2D` |
| L | `0x26` | Y | `0x15` |
| M | `0x32` | Z | `0x2C` |

### Numbers

| Key | Scancode | Shifted character |
|---|---:|---|
| 1 | `0x02` | `!` |
| 2 | `0x03` | `@` |
| 3 | `0x04` | `#` |
| 4 | `0x05` | `$` |
| 5 | `0x06` | `%` |
| 6 | `0x07` | `^` |
| 7 | `0x08` | `&` |
| 8 | `0x09` | `*` |
| 9 | `0x0A` | `(` |
| 0 | `0x0B` | `)` |

### Control and special keys

| Key | Scancode |
|---|---:|
| Escape | `0x01` |
| Backspace | `0x0E` |
| Tab | `0x0F` |
| Enter | `0x1C` |
| Left Ctrl | `0x1D` |
| Left Shift | `0x2A` |
| Right Shift | `0x36` |
| Left Alt | `0x38` |
| Space | `0x39` |
| Caps Lock | `0x3A` |
| F1–F10 | `0x3B`–`0x44` |
| Num Lock | `0x45` |
| Scroll Lock | `0x46` |
| F11 | `0x57` |
| F12 | `0x58` |

### Punctuation (US keyboard layout)

| Key | Scancode | Shifted character |
|---|---:|---|
| `-` | `0x0C` | `_` |
| `=` | `0x0D` | `+` |
| `[` | `0x1A` | `{` |
| `]` | `0x1B` | `}` |
| `;` | `0x27` | `:` |
| `'` | `0x28` | `"` |
| Backtick | `0x29` | `~` |
| Backslash | `0x2B` | `|` |
| `,` | `0x33` | `<` |
| `.` | `0x34` | `>` |
| `/` | `0x35` | `?` |

## 4. Key press vs key release

For ordinary one-byte keys in Set 1:

- **Make code**: key pressed.
- **Break code**: key released (make code + `0x80`).

| Key | Press | Release |
|---|---:|---:|
| A | `0x1E` | `0x9E` |
| B | `0x30` | `0xB0` |
| Enter | `0x1C` | `0x9C` |
| Left Shift | `0x2A` | `0xAA` |
| Space | `0x39` | `0xB9` |

Example: pressing and releasing A produces `0x1E`, then `0x9E`.

## 5. Extended keys

Many extended keys use an `0xE0` prefix. Read the following byte as part of the same event.

| Key | Make sequence |
|---|---|
| Arrow Up | `E0 48` |
| Arrow Down | `E0 50` |
| Arrow Left | `E0 4B` |
| Arrow Right | `E0 4D` |
| Right Ctrl | `E0 1D` |
| Right Alt | `E0 38` |
| Insert | `E0 52` |
| Delete | `E0 53` |
| Home | `E0 47` |
| End | `E0 4F` |
| Page Up | `E0 49` |
| Page Down | `E0 51` |
| Keypad Enter | `E0 1C` |

Example: Arrow Up release is `E0 C8`.

## 6. Converting scancodes into characters

A lookup table can map ordinary key press scancodes to lowercase characters:

```c
static const char keymap[128] = {
    [0x02] = '1', [0x03] = '2', [0x04] = '3',
    [0x05] = '4', [0x06] = '5', [0x07] = '6',
    [0x08] = '7', [0x09] = '8', [0x0A] = '9',
    [0x0B] = '0', [0x0E] = '\b', [0x0F] = '\t',
    [0x10] = 'q', [0x11] = 'w', [0x12] = 'e',
    [0x13] = 'r', [0x14] = 't', [0x15] = 'y',
    [0x16] = 'u', [0x17] = 'i', [0x18] = 'o',
    [0x19] = 'p', [0x1C] = '\n', [0x1E] = 'a',
    [0x1F] = 's', [0x20] = 'd', [0x21] = 'f',
    [0x22] = 'g', [0x23] = 'h', [0x24] = 'j',
    [0x25] = 'k', [0x26] = 'l', [0x2C] = 'z',
    [0x2D] = 'x', [0x2E] = 'c', [0x2F] = 'v',
    [0x30] = 'b', [0x31] = 'n', [0x32] = 'm',
    [0x39] = ' '
};
```

Check for extended prefixes and release events before indexing the table. Unmapped entries return `0`.

## 7. Modifier state

Keep track of modifiers separately from character conversion:

- Left and right Shift: update their state on press/release.
- Caps Lock: toggle its state on key press, not release.
- For letters, use `shift XOR caps_lock` to determine uppercase.
- For numbers and punctuation, use Shift to select the alternate character.
- Handle Enter, Backspace, Tab and arrow keys as terminal actions.

## 8. Remember

- Scancode = keyboard event code.
- ASCII = character representation.
- `0x60` = data port.
- `0x64` = status port.
- `0xE0` = extended-key prefix.
- In Set 1, ordinary release codes are press codes + `0x80`.
- Actual controller translation and firmware configuration determine which set your kernel receives.
