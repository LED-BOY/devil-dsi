# DevilutionX for Nintendo DSi — R13 prerelease

R13 speeds up drawing transparent dungeon tiles and animated sprites. The renderer remembers where compressed rows start and skips rows that the DSi display will omit. Cached sprites use the current lighting table only for visible samples. Both routines now run in the ARM9's fast instruction memory. The new row indexes cost about 18 KiB of extra RAM.

## Install

Extract `devilutionx-dsi-engine-r13.zip` to the root of the SD card, supply your own `sd:/devilutionx/DIABDAT.MPQ`, and launch `sd:/devilutionx-dsi.nds` through TWiLight Menu++ in DSi mode. To upgrade from R12, replace just the executable and keep the filename `devilutionx-dsi.nds`.

## Testing

The ARM build, ROM checks and host regression suite passed. New tests compared 36 scenes with transparent tiles and 1,800 sprite draws against a reference, including light changes, clipping, foliage and level transitions.

On a PC, a synthetic Balanced-mode test of 40,000 draws per case took 67 ms in R12 and 19 ms in R13 for repeated transparent tiles. A shared sprite with alternating light levels took 212 ms and 42 ms respectively. These are median routine times over five runs. Actual DSi FPS and combat pauses still need hardware testing.

For a hardware comparison, enable **Settings → Nintendo DSi → Performance Stats** and try the same crowded fight on R12 and R13 with identical settings. Compare FPS, Draw and Peak. Check walls, foliage and monster colors when moving between light and shadow.
