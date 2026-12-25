# Windows Keyboard Shortcut Launcher

A small Windows C++ utility that stores keyboard shortcuts in SQLite and launches their configured commands when those shortcuts are pressed.

## Requirements

- Windows
- MSYS2 UCRT64 with `g++`
- SQLite development package (`mingw-w64-ucrt-x86_64-sqlite3`)

## Build

Run these commands from the project directory:

```sh
g++ -std=c++17 sqlite.cpp -lsqlite3 -o sqlite.exe
g++ -std=c++17 keypress.cpp -lsqlite3 -o keypress.exe
```

## Configure shortcuts

Use the database tool to add or remove a shortcut:

INSERTION:
```sh
sqlite.exe insert CTRL+SHIFT+ALT+N "notepad.exe" "Notepad"
```
DELETION:
```sh
sqlite.exe delete CTRL+SHIFT+ALT+N
```

To view all stored shortcuts you can run 
```sh
sqlite.exe
```
Output:
```sh
+------------------+-----------------+-----------------------------+
| SHORTCUT         | PROGRAM NAME    | PROGRAM                     |
+------------------+-----------------+-----------------------------+
| CTRL+SHIFT+ALT+T | Command Prompt  | C:\Windows\system32\cmd.exe |
+------------------+-----------------+-----------------------------+

```

The key format is a supported modifier prefix followed by one supported key:

- `CTRL+SHIFT+ALT+<KEY>`
- `CTRL+SHIFT+<KEY>`
- `CTRL+ALT+<KEY>`
- `ALT+SHIFT+<KEY>`

Supported keys include letters, digits, F1-F12, and the named keys in `keys.hpp` (such as `SPACE` and `BACKSPACE`). Run `sqlite.exe help` to see the accepted formats and the current shortcut table.

## Run

Start the shortcut listener with:

```sh
keypress.exe
```

Hold `CTRL+SHIFT+ALT` and press `EXIT` (`ESC`) to quit, or `TOGGLE` (`MEDIA_PLAY_PAUSE`) to pause/resume shortcut handling.
Different beeps indicate pausing, resuming, and shutting down.

The database file, `shortcuts.db`, is created in the current working directory.
