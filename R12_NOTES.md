# DevilutionX for Nintendo DSi — R12 prerelease

R12 reduces drawing work without changing the camera or the Fast Drawing settings. Solid dungeon tiles and black floor diamonds now skip rows that never reach the display. In Balanced mode, a fully visible 32-row tile needs only 6 or 7 sampled rows. Fastest mode expands each sampled row once and copies it to the next display row.

## Install

Extract `devilutionx-dsi-engine-r12.zip` to the SD card root. Supply your own `sd:/devilutionx/DIABDAT.MPQ` and launch `devilutionx-dsi.nds` through TWiLight Menu++ in DSi mode. To upgrade from R11, replace the executable and keep the filename `devilutionx-dsi.nds`, support folders, settings, and saves.

## Testing

The packed tile renderer matched 90 reference scenes across five tile shapes, three lighting conditions, three drawing modes, and two viewport heights. The existing 168,000-span rendering comparison and host checks for controls, audio, saves, and reloads passed.

Hardware FPS and combat pauses still need testing. For a comparison, use the same save, movement route, and music and map settings on R11 and R12. Under **Settings → Nintendo DSi**, enable **Performance Stats** and compare FPS, Draw, and Peak in a busy dungeon. Check floors and walls near screen edges while moving.
