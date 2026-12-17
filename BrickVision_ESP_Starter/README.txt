BrickVision ESP Starter (Windows)
================================

This is a starter overlay shell, not a working live ESP yet.

What it includes:
- Borderless transparent topmost overlay.
- INSERT opens/closes the menu.
- END exits.
- F12 toggles a demo mannequin.
- Demo 2D box, skeleton, health bar, name, distance, hat and tracer toggles.
- 60 Hz redraw target.

Important limitation:
The screenshot only shows the rendered game image. It does not provide player coordinates,
skeleton joints, health, names, or camera matrices. This starter therefore draws a DEMO
target at screen centre. It does not read Brick Rigs memory, inspect game internals, or
identify real players. Live ESP requires a legitimate data source/API or a separate
computer-vision implementation, and may be restricted by game/server rules.

Build:
1. Install Visual Studio 2022 with "Desktop development with C++".
2. Open x64 Native Tools Command Prompt.
3. Run build.bat.
4. Launch BrickVision.exe. Use INSERT for menu, END to quit.

The program is intended for private testing with friends. It does not inject into the game
or bypass anti-cheat.
