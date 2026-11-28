# DevilutionX for Nintendo DSi

Play the original Diablo on the Nintendo DSi using DevilutionX and your own game data. The game runs on the bottom touchscreen. The top screen shows the automap during play and a magnified view of menus and inventory.

## Downloads

| Version | What to expect | SD card package |
| --- | --- | --- |
| **R10 · Stable** | Tested on a DSi. Includes native-resolution gameplay rendering, configurable controls, and sound effects. | [Download R10](https://github.com/LED-BOY/devil-dsi/releases/download/r10/devilutionx-dsi-engine-r10.zip) |
| **R11 · Prerelease** | Adds hold-X ground item highlighting and optional music. The ARM build and host tests passed. Audio quality and frame timing still need testing on a DSi. | [Download R11](https://github.com/LED-BOY/devil-dsi/releases/download/r11/devilutionx-dsi-engine-r11.zip) |

The `main` branch contains the R11 engine source. Each release page includes notes, a standalone executable, and checksums. [R10 release](https://github.com/LED-BOY/devil-dsi/releases/tag/r10) · [R11 release](https://github.com/LED-BOY/devil-dsi/releases/tag/r11)

## Install on a DSi

1. Extract the SD card package to the root of your SD card.
2. Copy `DIABDAT.MPQ` from your own copy of Diablo to `sd:/devilutionx/DIABDAT.MPQ`.
3. Open TWiLight Menu++ and launch `sd:/devilutionx-dsi.nds` in **DSi mode**.

To upgrade an existing R10 installation to R11, replace `sd:/devilutionx-dsi.nds` with the R11 executable, keeping that filename. Keep your game data, settings, and saves.

## Controls and settings

| Action | Default control |
| --- | --- |
| Move | D-pad |
| Point and left-click | Tap the bottom screen |
| Right-click at the pointer | L |
| Use a healing potion | R |
| Interact with a door, chest, or item | Tap X |
| Highlight items on the ground (R11) | Hold X for 0.3 seconds. Release to hide the green outlines. |
| Toggle the top-screen map | Hold START and press Down |
| Pan the magnified menu view | Hold L + R and use the D-pad, or touch the bottom screen while holding both buttons |

Open **Settings → Nintendo DSi** to configure the shoulder buttons, menu zoom, top map, drawing mode, enemy outlines, sound effects, and performance display. In R11, enable **Music** here to hear the menu, town, and dungeon tracks from your game archive. Music defaults to off and has its own switch.

## Proposed next version · R12

The proposed focus is brief pauses during crowded fights. To help narrow down the cause, enable **Performance Stats** on R11, load the same save, and repeat the same fight once with music off and once with it on. Keep the drawing and map settings the same. Report the FPS, slowest frame time, and whether the audio cuts out during a pause. These measurements will guide the first R12 optimization.

## Build on Windows

Install devkitPro's DS development tools (devkitARM, libnds, and Calico), native Windows CMake, and Ninja. With CMake and Ninja on your PATH, run this from the repository root in PowerShell.

```powershell
.\Build-DSi.ps1 -DevkitPro 'C:/devkitPro'
```

The script configures the dependencies and builds `build-dsi/devilutionx-dsi.nds`. See the [port documentation](DSI_PORT.md) for implementation and diagnostics. If startup fails, copy `sd:/devilutionx/dsi-startup.txt` before launching again. A handled error can also produce `sd:/devilutionx/dsi-error.txt`.

## Project and licenses

This unofficial port is based on DevilutionX 1.6.0-dev. Diablo game data must be supplied separately. The engine and third-party components retain their respective licenses, including LGPL-2.1-or-later for the bundled SDL 1.2.15 source. [Upstream DevilutionX](https://github.com/diasurgical/DevilutionX) · [Upstream README](UPSTREAM_README.md) · [License and notices](LICENSE.md)
