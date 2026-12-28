# DevilutionX for Nintendo DSi

Play the original Diablo on the Nintendo DSi using DevilutionX and your own game data. The game runs on the bottom touchscreen. The top screen shows the automap during play and a magnified view of menus and inventory.

## Downloads

| Version | What to expect | SD card package |
| --- | --- | --- |
| **R11 · Stable** | Hold X to highlight ground items. Enable optional music in Nintendo DSi settings. | [Download R11](https://github.com/LED-BOY/devil-dsi/releases/download/r11/devilutionx-dsi-engine-r11.zip) |
| **R12 · Prerelease** | Skips unused dungeon tile rows and reduces repeated work in Fastest mode. Hardware measurements are pending. | [Download R12](https://github.com/LED-BOY/devil-dsi/releases/download/r12/devilutionx-dsi-engine-r12.zip) |

See the [R12 testing notes](R12_NOTES.md) and [all releases](https://github.com/LED-BOY/devil-dsi/releases) for details and checksums.

## Install on a DSi

1. Extract the SD card package to the root of your SD card.
2. Copy `DIABDAT.MPQ` from your own copy of Diablo to `sd:/devilutionx/DIABDAT.MPQ`.
3. Open TWiLight Menu++ and launch `sd:/devilutionx-dsi.nds` in **DSi mode**.

To upgrade an existing R11 installation to R12, replace `sd:/devilutionx-dsi.nds` with the R12 executable, keeping that filename. Keep your game data, settings, and saves.

## Controls and settings

| Action | Default control |
| --- | --- |
| Move | D-pad |
| Point and left-click | Tap the bottom screen |
| Right-click at the pointer | L |
| Use a healing potion | R |
| Interact with a door, chest, or item | Tap X |
| Highlight items on the ground (R11 and later) | Hold X for 0.3 seconds. Release to hide the green outlines. |
| Toggle the top-screen map | Hold START and press Down |
| Pan the magnified menu view | Hold L + R and use the D-pad, or touch the bottom screen while holding both buttons |

Open **Settings → Nintendo DSi** to configure the shoulder buttons, menu zoom, top map, drawing mode, enemy outlines, sound effects, and performance display. Enable **Music** here to hear the menu, town, and dungeon tracks from your game archive. Music defaults to off and has its own switch.

## Build on Windows

Install devkitPro's DS development tools (devkitARM, libnds, and Calico), native Windows CMake, and Ninja. With CMake and Ninja on your PATH, run this from the repository root in PowerShell.

```powershell
.\Build-DSi.ps1 -DevkitPro 'C:/devkitPro'
```

The script configures the dependencies and builds `build-dsi/devilutionx-dsi.nds`. See the [port documentation](DSI_PORT.md) for implementation and diagnostics. If startup fails, copy `sd:/devilutionx/dsi-startup.txt` before launching again. A handled error can also produce `sd:/devilutionx/dsi-error.txt`.

## Project and licenses

This unofficial port is based on DevilutionX 1.6.0-dev. Diablo game data must be supplied separately. The engine and third-party components retain their respective licenses, including LGPL-2.1-or-later for the bundled SDL 1.2.15 source. [Upstream DevilutionX](https://github.com/diasurgical/DevilutionX) · [Upstream README](UPSTREAM_README.md) · [License and notices](LICENSE.md)
