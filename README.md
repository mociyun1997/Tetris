# Tetris (C + EasyX)

This is a Windows C game project. The game logic is in `main.c`; the small
`easyx_bridge.cpp` file adapts EasyX's C++ API for the C game code.

## Build

The project includes the EasyX header files and static library under
`third_party/easyx`, so it does not need EasyX installed separately.

The build requires MSYS2 UCRT64 with GCC and G++ at
`C:\msys64\ucrt64\bin`. In VS Code, open this folder and run **Terminal >
Run Build Task** (or press `Ctrl+Shift+B`). The executable is created at
`bin\main.exe`.

Run `bin\main.exe` to play. Use the arrow keys to move and rotate, Space to
hard-drop, P to pause, R to restart, and Esc to quit.

The current score is shown beside the board. Each successful row moved down
with the Down arrow adds 10 points, and each cleared line adds 100 points.
Automatic falling and hard drops do not add drop points. Restarting a game
resets the score. Every 10 cleared lines advances the level; each level
shortens the automatic fall interval by 50 ms, from 650 ms initially to a
100 ms minimum. Level progression does not affect scoring.
