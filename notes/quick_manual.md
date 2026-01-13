# 1️⃣ What this program really is

This program is a **minimal terminal UI (TUI)** that:

* Puts the terminal into **raw mode**
* Takes full control of keyboard input
* Prevents user editing
* Displays text like a viewer
* Restores the terminal safely on exit

This is the **same foundation** used by:

* `vim`
* `less`
* `htop`
* `tmux`

---

# 2️⃣ Global state: saving the terminal

```c
static struct termios orig_termios;
```

### Why this exists

* The terminal has **state**
* Raw mode **changes that state**
* If you don’t restore it, the terminal stays broken

Vim **always saves the original terminal settings**, even across crashes.

---

# 3️⃣ Restoring the terminal (critical)

```c
void disable_raw_mode(void) {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
}
```

### What this does

* Restores:

  * canonical mode
  * echo
  * signal handling
  * line buffering
* `TCSAFLUSH`:

  * Applies changes after flushing input
  * Prevents leftover keystrokes from leaking

### Why `atexit()` is used

```c
atexit(disable_raw_mode);
```

Even if `main()` exits early → terminal is restored.

---

# 4️⃣ Entering raw mode (the heart of the program)

```c
void enable_raw_mode(void) {
    tcgetattr(STDIN_FILENO, &orig_termios);
```

### `tcgetattr`

* Reads terminal settings from the **TTY driver**
* Not from your shell
* Not from stdin itself
* From the kernel terminal subsystem

---

### Copy original state

```c
struct termios raw = orig_termios;
```

Never modify the original directly.

---

### Disable canonical mode and echo

```c
raw.c_lflag &= ~(ECHO | ICANON);
```

#### What each flag does

| Flag     | Meaning                         |
| -------- | ------------------------------- |
| `ICANON` | Line buffering (Enter required) |
| `ECHO`   | Print typed characters          |

After disabling:

* Input is delivered **one byte at a time**
* Typed keys do **not appear**

This is **exactly how Vim works**.

---

### Input behavior control

```c
raw.c_cc[VMIN]  = 1;
raw.c_cc[VTIME] = 0;
```

#### Meaning

* Block until **1 byte** arrives
* No timeout

This gives:

```text
read() → blocks → key pressed → returns 1 byte
```

---

### Apply settings

```c
tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
```

Terminal is now **raw**.

---

# 5️⃣ Screen control (ANSI escapes)

```c
write(STDOUT_FILENO, "\x1b[2J\x1b[H", 7);
```

### Decoding the escape sequence

| Code   | Meaning                 |
| ------ | ----------------------- |
| `\x1b` | ESC                     |
| `[2J`  | Clear entire screen     |
| `[H`   | Move cursor to top-left |

This is **VT100 / ANSI control**, not C magic.

Vim uses **terminfo** to map this per-terminal.

---

# 6️⃣ Writing text

```c
write(STDOUT_FILENO, text, strlen(text));
```

Why `write()` instead of `printf()`?

* No buffering
* No locale formatting
* Predictable behavior

Terminal programs almost always use `write()`.

---

# 7️⃣ Input loop (event-driven core)

```c
while (1) {
    char c;
    if (read(STDIN_FILENO, &c, 1) == 1) {
        if (c == 'q')
            break;
    }
}
```

### What this loop is

This is a **simple event loop**:

* Wait for key
* Decide what to do
* Repeat

Vim’s loop is identical in spirit — just thousands of cases.

---

### Why `'q'` works immediately

Because:

* Raw mode
* No canonical buffering
* No echo

You get `'q'` instantly.

---

# 8️⃣ What this program does *not* do (yet)

Your program:

* ❌ Does not handle arrow keys
* ❌ Does not scroll
* ❌ Does not resize
* ❌ Does not redraw intelligently
* ❌ Does not handle signals

But **every one of these builds directly on this code**.

---

# 9️⃣ How Vim extends this

Vim adds:

### 🔹 Escape sequence parsing

Arrow keys produce:

```
ESC [ A
ESC [ B
ESC [ C
ESC [ D
```

You’d read multiple bytes and parse them.

---

### 🔹 Screen diffing

Vim:

* Keeps an internal screen buffer
* Only redraws what changed

---

### 🔹 Window resizing

```c
signal(SIGWINCH, handler);
ioctl(TIOCGWINSZ);
```

---

### 🔹 Crash safety

Vim restores terminal even after:

* Signals
* Exceptions
* Crashes

---

# Why this is important

You now understand:

✔ How terminals really work
✔ Why canonical mode exists
✔ Why `read()` behaves differently
✔ Why TUI programs feel “instant”

This is **core UNIX knowledge**.

---

# 1️⃣1️⃣ One sentence summary

> **This code takes control of the terminal driver and becomes the editor.**

---

## Want to go further?

I can:

* Add arrow-key scrolling
* Add file loading
* Implement paging like `less`
* Show how escape sequences are parsed
* Rewrite this using `ncurses`
* Explain why Ctrl-C doesn’t work here

Just tell me what you want next.

