#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "dsi_render.h"
#include "dsi_video.h"

enum { Width = 640, Height = 480, Pitch = 648, VramPitch = 130 };
static uint8_t canvas[Pitch * Height], reference[Pitch * Height];
static uint8_t expected[DSI_WIDTH * DSI_HEIGHT];
static uint8_t source[Width], map[256], blend[256][256];
static uint16_t output[VramPitch * DSI_HEIGHT];
static uint32_t random_state = 17;

static unsigned next_random(void)
{
    random_state = random_state * 1664525u + 1013904223u;
    return random_state >> 8;
}

static int check_mode(int mode, unsigned view_height)
{
    const unsigned repeat_x = mode == 2 ? 2 : 1;
    const unsigned repeat_y = mode == 1 || mode == 2 ? 2 : 1;
    const unsigned sample_width = DSI_WIDTH / repeat_x;
    const unsigned sample_height = DSI_HEIGHT / repeat_y;
    const unsigned native_rows = (view_height * DSI_HEIGHT + Height - 1) / Height;

    DsiDiscardPackedScene();
    memset(canvas, 0xa5, sizeof(canvas));
    for (unsigned y = 0; y < Height; ++y) {
        for (unsigned x = 0; x < Width; ++x) {
            reference[y * Pitch + x] = (x * 13 + y * 7) & 255;
            if (y >= view_height)
                canvas[y * Pitch + x] = reference[y * Pitch + x];
        }
    }
    if (!DsiBeginPackedScene(canvas, Pitch, Width, Height, view_height)) return 1;
    for (unsigned y = 0; y < view_height; ++y)
        if (!DsiSampleSpan(canvas + y * Pitch, reference + y * Pitch, Width, 0, NULL, NULL, 0)) return 2;
    DsiBeginWorldSamples(mode);

    for (unsigned n = 0; n < 4000; ++n) {
        const unsigned x = next_random() % Width;
        const unsigned y = next_random() % view_height;
        const unsigned length = 1 + next_random() % (Width - x);
        const unsigned kind = next_random() % 6;
        const unsigned color = next_random() & 255;
        const uint8_t *pixels = kind == 0 ? NULL : source;
        const uint8_t *translation = kind == 2 || kind == 4 ? map : NULL;
        const uint8_t (*mix)[256] = kind == 3 || kind == 4 ? blend : NULL;
        for (unsigned i = 0; i < length; ++i) {
            uint8_t value = pixels ? pixels[i] : color;
            uint8_t *dst = reference + y * Pitch + x + i;
            if (kind == 5 && value == 0) continue;
            if (translation) value = translation[value];
            *dst = mix ? (kind == 4 ? mix[*dst][value] : mix[value][*dst]) : value;
        }
        uint8_t *dst = canvas + y * Pitch + x;
        if (kind == 5) {
            if (!DsiSampleKeyedSpan(dst, pixels, length)) return 3;
        } else if (!DsiSampleSpan(dst, pixels, length, color, translation, mix, kind == 4)) {
            return 4;
        }
    }

    /* Exercise clipped, cached rows whose visibility changes with the grid. */
    uint8_t sprite[16];
    for (unsigned row = 0; row < 8; ++row) {
        sprite[row * 2] = 175; /* Opaque fill of 16 pixels. */
        sprite[row * 2 + 1] = 20 + row;
    }
    DsiClearSpriteCache();
    for (int bottom = 0; bottom < 20; ++bottom) {
        const int left = bottom - 10;
        DsiDrawCachedClx(canvas, Pitch, Width, view_height, left, bottom,
            sprite, sizeof(sprite), 16, 8, map);
        if (!DsiDrawCachedClx(canvas, Pitch, Width, view_height, left, bottom,
                sprite, sizeof(sprite), 16, 8, map)) return 5;
        for (int row = 0; row < 8; ++row) {
            const int y = bottom - row;
            if (y < 0 || y >= (int)view_height) continue;
            for (int col = 0; col < 16; ++col)
                if (left + col >= 0)
                    reference[y * Pitch + left + col] = map[20 + row];
        }
    }

    DsiEndWorldSamples();
    for (unsigned y = 0; y < native_rows; ++y) {
        const unsigned sy = (y / repeat_y) * Height / sample_height;
        for (unsigned x = 0; x < DSI_WIDTH; ++x) {
            const unsigned sx = (x / repeat_x) * Width / sample_width;
            expected[y * DSI_WIDTH + x] = reference[sy * Pitch + sx];
        }
    }

    /* Overlay samples must use all native rows and columns after expansion.
     * In Fastest mode these odd rows/columns were absent from world drawing. */
    if (view_height > 2) {
        if (!DsiSampleSpan(canvas + 2 * Pitch, source, Width, 0, NULL, NULL, 0)) return 6;
        for (unsigned x = 0; x < DSI_WIDTH; ++x)
            expected[DSI_WIDTH + x] = source[x * Width / DSI_WIDTH];
    }
    if (!DsiSampleSpan(canvas + 637, NULL, 1, 193, NULL, NULL, 0)) return 7;
    expected[255] = 193;
    DsiEndSceneSamples(0);

    unsigned rows;
    const uint8_t *scene = DsiPackedScene(canvas, Pitch, &rows);
    if (!scene || rows != native_rows || memcmp(scene, expected, rows * DSI_WIDTH)) return 8;
    for (unsigned y = 0; y < view_height; ++y)
        for (unsigned x = 0; x < Pitch; ++x)
            if (canvas[y * Pitch + x] != 0xa5) return 9;

    memset(output, 0xb3, sizeof(output));
    if (!dsi_present_game_index8(canvas, Pitch, scene, rows, output, VramPitch)) return 10;
    for (unsigned y = 0; y < DSI_HEIGHT; ++y) {
        for (unsigned x = 0; x < DSI_WIDTH; ++x) {
            const uint8_t want = y < rows ? expected[y * DSI_WIDTH + x]
                : reference[(y * Height / DSI_HEIGHT) * Pitch + x * Width / DSI_WIDTH];
            const uint8_t got = output[y * VramPitch + x / 2] >> (8 * (x & 1));
            if (want != got) return 11;
        }
        if (output[y * VramPitch + 128] != 0xb3b3 || output[y * VramPitch + 129] != 0xb3b3) return 12;
    }
    DsiRestorePackedScene();
    return 0;
}

static int compare_packed(int mode, unsigned height)
{
    DsiEndSceneSamples(0);
    unsigned rows;
    const uint8_t *scene = DsiPackedScene(canvas, Pitch, &rows);
    if (!scene || rows != (height * DSI_HEIGHT + Height - 1) / Height) return 1;
    for (unsigned y = 0; y < rows; ++y) {
        unsigned sy = (mode ? y & ~1u : y) * Height / DSI_HEIGHT;
        for (unsigned x = 0; x < DSI_WIDTH; ++x) {
            unsigned sx = (mode == 2 ? x & ~1u : x) * Width / DSI_WIDTH;
            if (scene[y * DSI_WIDTH + x] != reference[sy * Pitch + sx]) return 2;
        }
    }
    return 0;
}

/* Walk the original bottom-up CEL stream sequentially, including rows
 * skipped by the packed renderer, to check offsets and clipping. */
static int check_tiles(int mode, unsigned height)
{
    uint8_t tile[1024];
    for (unsigned i = 0; i < sizeof(tile); ++i) tile[i] = next_random();
    for (int shape = DSI_SQUARE; shape <= DSI_RIGHT_TRAPEZOID; ++shape) {
        const int triangle = shape == DSI_LEFT_TRIANGLE || shape == DSI_RIGHT_TRIANGLE;
        const int left = shape == DSI_LEFT_TRIANGLE || shape == DSI_LEFT_TRAPEZOID;
        for (int lighting = 0; lighting < 3; ++lighting) {
            const uint8_t *pixels = lighting == 2 ? NULL : tile;
            const uint8_t *table = lighting == 1 ? map : NULL;
            DsiDiscardPackedScene();
            memset(reference, 37, sizeof(reference));
            if (!DsiBeginPackedScene(canvas, Pitch, Width, Height, height)) return 1;
            DsiBeginWorldSamples(mode);
            for (unsigned y = 0; y < height; ++y)
                DsiSampleSpan(canvas + y * Pitch, NULL, Width, 37, NULL, NULL, 0);
            for (int y = 9; y < (int)height + 32; y += 37) {
                for (int x = -17; x < Width; x += 36) {
                    if (!DsiDrawPackedTile(canvas, Pitch, Width, height, x, y, shape, pixels, table)) return 2;
                    int offset = 0;
                    for (int line = 0; line < (triangle ? 31 : 32); ++line) {
                        int n = 32;
                        if (shape != DSI_SQUARE && line < 16) n = (line + 1) * 2;
                        if (triangle && line >= 16) n = (31 - line) * 2;
                        for (int i = 0; i < n; ++i) {
                            const int xx = x + (left ? 32 - n : 0) + i;
                            if ((unsigned)xx >= Width || (unsigned)(y - line) >= height) continue;
                            const uint8_t value = pixels ? pixels[offset + i] : 0;
                            reference[(y - line) * Pitch + xx] = table ? table[value] : value;
                        }
                        offset += n;
                    }
                }
            }
            if (compare_packed(mode, height)) return 3;
        }
    }
    return 0;
}

static int check_transparent(int mode, int rows, int lighting, int mixed)
{
    enum { View = 352 };
    uint8_t encoded[32 * 64], pixels[32][32], opaque[32][32];
    const uint8_t *table = lighting == 1 ? map : NULL;
    DsiDiscardPackedScene();
    memset(reference, 0, sizeof(reference));
    if (!DsiBeginPackedScene(canvas, Pitch, Width, Height, View)) return 1;
    DsiBeginWorldSamples(mode);
    for (int level = 0; level < 2; ++level) {
        /* Reuse the same storage for a different CEL after a level change. */
        DsiClearTileRows();
        unsigned size = 0;
        for (int line = 0; line < rows; ++line) {
            for (int x = 0; x < 32;) {
                int n = 1 + next_random() % (32 - x);
                const int solid = next_random() & 1;
                encoded[size++] = solid ? n : -n;
                for (int i = 0; i < n; ++i, ++x) {
                    opaque[line][x] = solid;
                    if (solid) encoded[size++] = pixels[line][x] = next_random();
                }
            }
        }
        for (int y = 6; y < View + rows; y += rows - 3) {
            for (int x = -14; x < Width; x += 29) {
                if (!DsiDrawPackedRleTile(canvas, Pitch, Width, View, x, y, rows, encoded,
                        lighting == 2, table, mixed ? blend : NULL)) return 2;
                for (int line = 0; line < rows; ++line) {
                    if ((unsigned)(y - line) >= View) continue;
                    for (int i = 0; i < 32; ++i) {
                        if (!opaque[line][i] || (unsigned)(x + i) >= Width) continue;
                        uint8_t *dst = reference + (y - line) * Pitch + (x + i);
                        uint8_t v = lighting == 2 ? 0 : pixels[line][i];
                        if (table) v = table[v];
                        *dst = mixed ? (table ? blend[*dst][v] : blend[v][*dst]) : v;
                    }
                }
            }
        }
    }
    return compare_packed(mode, View);
}

static int check_sprite_lighting(int mode)
{
    /* 8x6, with an empty row, a fill crossing a row boundary and literals. */
    uint8_t sprite[] = { 8, 181, 31, 250, 11, 22, 33, 44, 55, 66, 8, 183, 40, 8 };
    uint8_t light[256];
    DsiDiscardPackedScene();
    DsiClearSpriteCache();
    memset(reference, 0, sizeof(reference));
    if (!DsiBeginPackedScene(canvas, Pitch, Width, Height, 352)) return 1;
    DsiBeginWorldSamples(mode);
    for (int n = 0; n < 600; ++n) {
        int x = (n % 3 == 0 ? -4 : n % 3 == 1 ? 635 : n);
        int y = n % 357;
        for (int i = 0; i < 256; ++i) light[i] = i + n;
        const uint8_t *table = n % 4 ? light : NULL;
        sprite[2] = n / 30;
        if (n == 0) DsiDrawCachedClx(canvas, Pitch, Width, 352, x, y, sprite, sizeof(sprite), 8, 6, table);
        if (!DsiDrawCachedClx(canvas, Pitch, Width, 352, x, y, sprite, sizeof(sprite), 8, 6, table)) return 2;
        for (int p = 8; p < 40; ++p) {
            int xx = x + p % 8, yy = y - p / 8;
            if ((p >= 24 && p < 32) || (unsigned)xx >= Width || (unsigned)yy >= 352) continue;
            uint8_t value = p < 18 ? sprite[2] : p < 24 ? sprite[4 + p - 18] : 40;
            reference[yy * Pitch + xx] = table ? table[value] : value;
        }
    }
    return compare_packed(mode, 352);
}

int main(void)
{
    for (unsigned i = 0; i < Width; ++i) source[i] = i % 7 == 0 ? 0 : (i * 11) & 255;
    for (unsigned i = 0; i < 256; ++i) {
        map[i] = 255 - i;
        for (unsigned j = 0; j < 256; ++j) blend[i][j] = (i * 3 + j * 7) & 255;
    }
    const unsigned heights[] = { 1, 3, 351, 352, 479, 480 };
    const int modes[] = { 1, 2, 0, 2, 1, 99, -1 };
    for (unsigned i = 0; i < sizeof(heights) / sizeof(heights[0]); ++i) {
        for (unsigned j = 0; j < sizeof(modes) / sizeof(modes[0]); ++j) {
            const int result = check_mode(modes[j], heights[i]);
            if (result) {
                fprintf(stderr, "FAIL: fast mode %d, viewport %u, check %d\n", modes[j], heights[i], result);
                return result;
            }
        }
    }
    /* Menu reader uses the full logical grid even if fast drawing is requested. */
    memset(canvas, 0, sizeof(canvas));
    DsiBeginSceneSamples(canvas, Pitch, Width, Height, 352);
    if (DsiDrawPackedTile(canvas, Pitch, Width, 352, 0, 31, DSI_SQUARE, source, NULL)) return 15;
    DsiBeginWorldSamples(2);
    if (!DsiSampleSpan(canvas + 2 * Pitch, NULL, Width, 77, NULL, NULL, 0)) return 13;
    DsiEndSceneSamples(1);
    if (canvas[2 * Pitch] != 77 || canvas[2 * Pitch + 637] != 77) return 14;
    puts("PASS: R9 fast drawing modes match sampled reference over 168000 spans, cached sprites, clipped viewports, native overlays, HUD and menu fallback");
    for (int mode = 0; mode <= 2; ++mode) {
        if (check_tiles(mode, 352) || check_tiles(mode, 480)) return 16;
    }
    puts("PASS: R12 packed tiles match 90 reference scenes across shapes, lighting, clipping and drawing modes");
    for (int mode = 0; mode < 3; ++mode) {
        if (check_sprite_lighting(mode)) return 17;
        for (int rows = 16; rows <= 32; rows += 16)
            for (int lighting = 0; lighting < 3; ++lighting)
                for (int mixed = 0; mixed < 2; ++mixed)
                    if (check_transparent(mode, rows, lighting, mixed)) return 18;
    }
    puts("PASS: R13 transparent tiles match 36 reference scenes and 1800 sprite draws with changing lighting");
    return 0;
}
