// Renders every screen with the firmware's own u8g2 and fonts, and fails on text that leaves the
// screen, needs a glyph the font lacks, is cut short, or shares pixels with other text or graphics;
// on graphics off the screen; and on calls that don't do what ink.h says. Usage: render <out dir>
#include "../gallery/screens.h"
#include <u8g2.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Canvas {
    u8g2_t fb;
};
#define FRAMES 192
static Canvas C;
static int fails;
static const char* now;
static struct {
    int x0, y0, x1, y1;
    char s[40];
} T[64];
static int tn, allow_cut;
static int bit(const uint8_t* b, int x, int y) {
    return b[(y / 8) * 128 + x] >> (y % 8) & 1;
}
static int pixel(int x, int y) {
    return bit(u8g2_GetBufferPtr(&C.fb), x, y);
}
static int on_screen(int x, int y) {
    return x >= 0 && x < 128 && y >= 0 && y < 64;
}
static uint8_t disp(u8x8_t* u, uint8_t m, uint8_t a, void* p) {
    static const u8x8_display_info_t i = {
        .tile_width = 16, .tile_height = 8, .pixel_width = 128, .pixel_height = 64};
    (void)a;
    (void)p;
    if(m == U8X8_MSG_DISPLAY_SETUP_MEMORY) u8x8_d_helper_display_setup_memory(u, &i);
    return 1;
}
static uint8_t nop(u8x8_t* u, uint8_t m, uint8_t a, void* p) {
    (void)u;
    (void)m;
    (void)a;
    (void)p;
    return 1;
}
static void bad(const char* why, const char* s) {
    printf("FAIL %s: %s \"%s\"\n", now, why, s);
    fails++;
}
// Graphics must stay on the screen and off the text already there. XOR may cross it (the hold bar)
static uint8_t was[1024];
static void before(int x, int y, int w, int h) {
    memcpy(was, u8g2_GetBufferPtr(&C.fb), 1024);
    if(w > 0 && h > 0 && (x < 0 || y < 0 || x + w > 128 || y + h > 64))
        bad("graphics off screen", "");
}
static void after(void) {
    for(int i = 0; i < tn && C.fb.draw_color < 2; i++)
        for(int y = T[i].y0; y <= T[i].y1; y++)
            for(int x = T[i].x0; x < T[i].x1; x++)
                if(on_screen(x, y) && pixel(x, y) != bit(was, x, y)) {
                    bad("graphics over text", T[i].s);
                    return;
                }
}
void canvas_clear(Canvas* c) {
    u8g2_ClearBuffer(&c->fb);
    tn = 0;
}
void canvas_set_color(Canvas* c, Color k) {
    u8g2_SetDrawColor(&c->fb, k);
}
void canvas_set_font(Canvas* c, Font f) {
    const uint8_t* t[] = {
        u8g2_font_helvB08_tr,
        u8g2_font_haxrcorp4089_tr,
        u8g2_font_profont11_mr,
        u8g2_font_profont22_tn,
        u8g2_font_5x7_tr};
    u8g2_SetFontMode(&c->fb, 1);
    u8g2_SetFont(&c->fb, t[f]);
}
void canvas_draw_str(Canvas* c, int32_t x, int32_t y, const char* s) {
    if(!s || !*s) return; // NULL as the firmware does
    const int w = u8g2_GetUTF8Width(&c->fb, s), desc = strpbrk(s, "gjpqy,;()_") ? 2 : 0;
    const int top = y - u8g2_GetAscent(&c->fb) + 1;
    for(const char* q = s; *q; q++)
        if(!u8g2_IsGlyph(&c->fb, (uint8_t)*q)) bad("no glyph", s);
    if(x < 0 || x + w > 129 || top < 0 || y + desc > 64) bad("off screen", s);
    for(int i = 0; i < tn; i++)
        if(x < T[i].x1 && x + w > T[i].x0 && top < T[i].y1 && y > T[i].y0) {
            bad("overlaps", s);
            printf("   with \"%s\"\n", T[i].s);
        }
    if(tn < 64) {
        T[tn].x0 = x;
        T[tn].x1 = x + w - 1;
        T[tn].y0 = top;
        T[tn].y1 = y;
        snprintf(T[tn].s, 40, "%s", s);
        tn++;
    }
    // The ground under the text must be plain: white for black text, black for white text
    int dirty = 0;
    for(int j = top; j <= y; j++)
        for(int i = x; i < x + w - 1; i++)
            dirty |= on_screen(i, j) && pixel(i, j) == c->fb.draw_color;
    if(dirty) bad("drawn over graphics", s);
    if(!allow_cut && strlen(s) > 2 && !strcmp(s + strlen(s) - 2, "..")) bad("cut short", s);
    u8g2_DrawUTF8(&c->fb, x, y, s);
}
void canvas_draw_str_aligned(Canvas* c, int32_t x, int32_t y, Align h, Align v, const char* s) {
    int w = u8g2_GetUTF8Width(&c->fb, s), a = u8g2_GetAscent(&c->fb);
    x -= h == AlignRight ? w : h == AlignCenter ? w / 2 : 0;
    y += v == AlignTop ? a : v == AlignCenter ? a / 2 : 0;
    canvas_draw_str(c, x, y, s);
}
uint16_t canvas_string_width(Canvas* c, const char* s) {
    return s ? u8g2_GetUTF8Width(&c->fb, s) : 0;
}
size_t canvas_glyph_width(Canvas* c, uint16_t g) {
    return u8g2_GetGlyphWidth(&c->fb, g);
}
// Dots are not checked: ink_sheet dims over text with them
void canvas_draw_dot(Canvas* c, int32_t x, int32_t y) {
    u8g2_DrawPixel(&c->fb, x, y);
}
void canvas_draw_line(Canvas* c, int32_t a, int32_t b, int32_t d, int32_t e) {
    before(a < d ? a : d, b < e ? b : e, abs(a - d) + 1, abs(b - e) + 1);
    u8g2_DrawLine(&c->fb, a, b, d, e);
    after();
}
void canvas_draw_box(Canvas* c, int32_t x, int32_t y, size_t w, size_t h) {
    before(x, y, w, h);
    u8g2_DrawBox(&c->fb, x, y, w, h);
    after();
}
void canvas_draw_frame(Canvas* c, int32_t x, int32_t y, size_t w, size_t h) {
    before(x, y, w, h);
    u8g2_DrawFrame(&c->fb, x, y, w, h);
    after();
}
void canvas_draw_rbox(Canvas* c, int32_t x, int32_t y, size_t w, size_t h, size_t r) {
    // A white box covers what is under it, so that text can no longer collide
    if(c->fb.draw_color == 0)
        for(int i = 0; i < tn; i++)
            if(T[i].x1 >= x && T[i].x0 < x + (int)w && T[i].y1 >= y && T[i].y0 < y + (int)h)
                T[i--] = T[--tn];
    before(x, y, w, h);
    u8g2_DrawRBox(&c->fb, x, y, w, h, r);
    after();
}
void canvas_draw_rframe(Canvas* c, int32_t x, int32_t y, size_t w, size_t h, size_t r) {
    before(x, y, w, h);
    u8g2_DrawRFrame(&c->fb, x, y, w, h, r);
    after();
}
void canvas_draw_circle(Canvas* c, int32_t x, int32_t y, size_t r) {
    before(x - r, y - r, 2 * r + 1, 2 * r + 1);
    u8g2_DrawCircle(&c->fb, x, y, r, U8G2_DRAW_ALL);
    after();
}
void canvas_draw_disc(Canvas* c, int32_t x, int32_t y, size_t r) {
    before(x - r, y - r, 2 * r + 1, 2 * r + 1);
    u8g2_DrawDisc(&c->fb, x, y, r, U8G2_DRAW_ALL);
    after();
}
void canvas_draw_xbm(Canvas* c, int32_t x, int32_t y, size_t w, size_t h, const uint8_t* bits) {
    before(x, y, w, h);
    u8g2_DrawXBM(&c->fb, x, y, w, h, bits);
    after();
}

static void begin(const char* n) {
    if(C.fb.draw_color != ColorBlack) bad("colour left set", "");
    now = n;
    canvas_clear(&C);
    canvas_set_color(&C, ColorBlack);
    canvas_set_font(&C, FontSecondary);
}
static void expect(int ok, const char* what) {
    if(!ok) bad("check", what);
}
static int shown(const char* s) {
    for(int i = 0; i < tn; i++)
        if(!strcmp(T[i].s, s)) return 1;
    return 0;
}
// Keys must be as many separate blocks as there are labels
static void blocks(int want) {
    const uint8_t* b = u8g2_GetBufferPtr(&C.fb);
    int n = 0;
    for(int x = 0, last = 0; x < 128; x++) {
        int on = (b[768 + x] & 0xF0) || b[896 + x];
        n += on && !last;
        last = on;
    }
    expect(n == want, "separate keys");
}
static void stress(void) {
    const char* L = "A very long label that can never fit on one line";
    const char* texts[] = {NULL, "", "OK", "Overwrite", L};
    allow_cut = 1;
    for(int a = 0; a < 5; a++)
        for(int b = 0; b < 5; b++) {
            begin("header");
            ink_header(&C, texts[a], texts[b]);
            begin("header adjust");
            ink_header_adjust(&C, texts[a], texts[b]);
            begin("fact");
            ink_fact(&C, 2, 41, 56, texts[a], texts[b]);
            ink_fact(&C, 70, 41, 56, texts[b], texts[a]);
            begin("row");
            for(int i = 0; i < 4; i++)
                ink_row(
                    &C, i, i == 3, i % 2 ? InkGlyphFile : InkGlyphNone, texts[a], texts[b], i % 2);
            expect(pixel(1, 57), "focus");
            begin("tab");
            ink_header_tab(&C, texts[a], texts[b]);
            expect(pixel(127, 1) == (b > 1), "tab only with a name");
            expect(tn == (a > 1) + (b > 1), "title and tab");
            begin("footer");
            ink_footer(&C, texts[a]);
            expect(pixel(0, 52) == (a > 1), "rule only with text");
            expect(tn == (a > 1), "footer text");
            begin("verdict text");
            ink_verdict_text(&C, 60, 40, texts[a], texts[b], texts[a]);
            expect(tn == 2 * (a > 1) + (b > 1), "all lines");
            for(int x = 100; x < 128; x++)
                for(int y = 0; y < 64; y++)
                    if(pixel(x, y)) expect(0, "stays in its width");
            begin("verdict");
            ink_verdict(&C, InkGlyphCross, texts[a], texts[b], texts[a]);
            for(int k = 0; k < 5; k++) {
                begin("keys");
                ink_keys(&C, texts[a], texts[b], texts[k]);
                blocks((a > 1) + (b > 1) + (k > 1));
            }
        }
    // Focus inverts exactly its rounded box, whatever the size, and never by halves
    for(int w = -1; w < 24; w++)
        for(int h = -1; h < 24; h++) {
            begin("focus");
            canvas_draw_dot(&C, 11, 21);
            ink_focus(&C, 10, 20, w, h);
            int ok = 1;
            for(int y = 0; y < 64; y++)
                for(int x = 0; x < 128; x++) {
                    const int i = x - 10, j = y - 20;
                    const int in = w > 2 && h > 2 && i >= 0 && j >= 0 && i < w && j < h &&
                                   !((i == 0 || i == w - 1) && (j == 0 || j == h - 1));
                    ok &= pixel(x, y) == (in ^ (x == 11 && y == 21));
                }
            expect(ok, "box");
        }
    static uint8_t stock[1024];
    begin("focus shape");
    canvas_draw_rbox(&C, 0, 15, 123, INK_ROW_H, 2);
    memcpy(stock, u8g2_GetBufferPtr(&C.fb), 1024);
    begin("focus shape");
    ink_focus(&C, 0, 15, 123, INK_ROW_H);
    expect(!memcmp(stock, u8g2_GetBufferPtr(&C.fb), 1024), "same as the stock rounded box");
    const char* acts[] = {NULL, "Delete", "Format the memory card", "Overwrite the original card"};
    for(int a = 0; a < 4; a++)
        for(int p = -1; p < 4; p++) {
            begin("hold");
            ink_keys_hold(&C, acts[a], p / 2.f);
            memcpy(stock, u8g2_GetBufferPtr(&C.fb), 1024);
            // The same bar on every key, and only Right looks like ink_keys_hold
            for(int k = 0; k <= InputKeyMAX; k++) {
                begin("hold on");
                ink_keys_hold_on(&C, k, acts[a], p / 2.f);
                expect(
                    pixel(126, 53) == (p >= 2) && pixel(127, 53) && pixel(60, 53) == (p >= 1),
                    "bar");
                const bool same = !memcmp(stock, u8g2_GetBufferPtr(&C.fb), 1024);
                expect(same == (k == InputKeyRight), "ink_keys_hold is Right");
            }
        }
    // The bar must keep moving evenly past 255, where an 8-bit counter would jump
    unsigned char before[1024];
    begin("busy");
    ink_busy(&C, 2, 18, 124, 256 % 12);
    memcpy(before, u8g2_GetBufferPtr(&C.fb), 1024);
    begin("busy");
    ink_busy(&C, 2, 18, 124, 256);
    expect(!memcmp(before, u8g2_GetBufferPtr(&C.fb), 1024), "phase 256");
    begin("NaN gauge");
    ink_gauge(&C, 0, 20, 128, 0.f / 0.f, 1.f);
    begin("reading");
    ink_reading(&C, 33, "-1234567.8", L);
    begin("reading");
    ink_reading(&C, 33, "1", L);
    begin("reading");
    ink_reading(&C, 33, "1", NULL);
    InkWire w[18];
    for(int i = 0; i < 18; i++)
        w[i] = (InkWire){i + 1, "RESET_N_LONG_NAME", i & 1};
    for(int i = 0; i < 18; i++) {
        static uint8_t normal[1024];
        begin("wire");
        ink_wire(&C, w, 18, i, false);
        ink_keys(&C, "Prev", "All", "Next");
        // Pin 1 is at the left and the gap follows pin 8
        expect(pixel(6 + i * 6 + (i > 7 ? 13 : 0), 38), "arrow on pin");
        memcpy(normal, u8g2_GetBufferPtr(&C.fb), 1024);
        begin("wire flipped");
        ink_wire(&C, w, 18, i, true);
        ink_keys(&C, "Prev", "All", "Next");
        int mirrored = 1;
        for(int y = 36; y < 50; y++)
            for(int x = 0; x < 128; x++)
                mirrored &= pixel(127 - x, y) == bit(normal, x, y);
        expect(mirrored, "header is the exact mirror");
    }
    begin("wires");
    ink_wire_all(&C, w, 18);
    ink_keys(&C, NULL, "One by one", NULL);
    for(int n = 5; n < 300; n += 59)
        for(int o = 0; o < 2; o++) {
            InkList l = {n - 1, o ? n - 4 : 0};
            begin("scrollbar");
            ink_scrollbar(&C, &l, n, 4);
            expect(pixel(127, 15) == !o && pixel(127, 62) == o, "thumb at the end");
        }
    begin("scrollbar");
    ink_scrollbar(&C, &(InkList){0}, 4, 4);
    expect(!pixel(127, 15), "all fit");
    begin("shown");
    ink_header(&C, "a", "b");
    ink_verdict(&C, InkGlyphCheck, "c", "d", "e");
    ink_keys(&C, "f", "g", "h");
    expect(
        shown("a") && shown("b") && shown("c") && shown("d") && shown("e") && shown("f") &&
            shown("g") && shown("h"),
        "all text");
    begin("shown");
    ink_reading(&C, 33, "1", "V");
    ink_fact(&C, 2, 45, 58, "a", "b");
    expect(shown("1") && shown("V") && shown("a") && shown("b"), "all text");
    begin("shown");
    ink_wire_all(&C, (InkWire[]){{1, "a", 1}, {2, "b", 0}}, 2);
    expect(shown("(a)") && shown("b"), "brackets");
    begin("gauge");
    ink_gauge(&C, 0, 20, 128, 5.f, -1.f);
    expect(pixel(125, 23) && !pixel(126, 23), "full");
    begin("long");
    ink_str_fit(
        &C,
        0,
        20,
        "iiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiii",
        128);
    static const char* const pins[] = {
        "5V",
        "A7",
        "A6",
        "A4",
        "B3",
        "B2",
        "C3",
        "GND",
        "3V3",
        "SWC",
        "GND",
        "SIO",
        "TX",
        "RX",
        "C1",
        "C0",
        "1W",
        "GND"};
    for(int i = 0; i < 18; i++) {
        char n[4];
        snprintf(n, 4, "%d", i + 1);
        begin("pin name");
        ink_wire(&C, w, 18, i, false);
        expect(shown(pins[i]) && shown(n), pins[i]);
    }
    // Pin 1 required and solid, pin 5 optional and checkered, pin 3 not used
    begin("few wires");
    ink_wire(&C, (InkWire[]){{1, "a", 0}, {5, "b", 1}}, 2, 0, false);
    expect(
        pixel(4, 42) && pixel(5, 42) && pixel(28, 42) && !pixel(29, 42) && !pixel(16, 42) &&
            pixel(18, 44),
        "pin marks");
    // Text that just fits stays whole; 1 px less and it is cut
    begin("just fits");
    int fits = canvas_string_width(&C, "Overwrite");
    ink_str_fit(&C, 0, 20, "Overwrite", fits);
    expect(shown("Overwrite"), "whole");
    begin("just too wide");
    ink_str_fit(&C, 0, 20, "Overwrite", fits - 1);
    char most[12] = "";
    for(int n = 1; n < 9; n++) {
        char cut[12];
        snprintf(cut, sizeof(cut), "%.*s..", n, "Overwrite");
        if(canvas_string_width(&C, cut) + 1 < fits) strcpy(most, cut); // the kit keeps 1 px spare
    }
    expect(shown(most), "cut as little as needed");
    begin("no name");
    ink_wire_all(&C, (InkWire[]){{1, NULL, 0}}, 1);
    expect(!shown("(null)"), "NULL wire");
    begin("wide reading");
    ink_reading(&C, 33, "-12345678.90", "Hz");
    expect(shown("-12345678.90") && shown("Hz"), "whole number");
    begin("wide reading");
    ink_reading(&C, 33, "-1234567.8", "Hz");
    expect(shown("-1234567.8") && shown("Hz"), "unit kept");
    begin("wide reading");
    ink_reading(&C, 33, "123456789012345678901234567890", "Hz");
    expect(shown("Hz"), "unit kept");
    begin("reading");
    ink_reading(&C, 33, NULL, "Hz");
    ink_reading(&C, 33, "", NULL);
    begin("no badge");
    ink_verdict(&C, InkGlyphNone, "a", "b", "c");
    expect(!pixel(11, 25), "badge");
    begin("glyphs");
    ink_glyph(&C, 0, 0, InkGlyphCheck);
    ink_glyph(&C, 20, 0, InkGlyphCross);
    expect(pixel(8, 2) && !pixel(0, 1) && pixel(20, 1) && pixel(27, 1), "check and cross");
    begin("check");
    expect(
        ink_check(&C, 5, 40, InkGlyphCheck, "CRC") == 16 + canvas_string_width(&C, "CRC"),
        "x after it");
    ink_check(&C, 60, 40, InkGlyphNone, L);
    ink_check(&C, 5, 60, InkGlyphCross, NULL);
    static float wave[300];
    for(int i = 0; i < 300; i++)
        wave[i] = i >= 298;
    begin("long trace");
    ink_trace(&C, 30, 20, wave, 300);
    expect(
        pixel(127, 30) && pixel(124, 30) && !pixel(123, 30) && pixel(0, 49),
        "newest 64 at the right");
    begin("short trace");
    ink_trace(&C, 30, 20, wave + 298, 2);
    expect(pixel(127, 30) && !pixel(123, 49), "right aligned");
    begin("empty trace");
    ink_trace(&C, 30, 20, wave, 0);
    expect(!pixel(127, 49), "empty");
    begin("mark");
    ink_gauge(&C, 0, 20, 128, 0, 0.f);
    expect(pixel(2, 16), "mark at 0");
    begin("no mark");
    ink_gauge(&C, 0, 20, 128, 0, -1.f);
    expect(!pixel(2, 16), "no mark");
    // The tab takes at most half the screen, and the title all but a gap of the rest
    begin("tab room");
    ink_header_tab(&C, "A very lo", L); // 44 px, just fits
    expect(shown("A very lo") && pixel(50, 5) && !pixel(49, 5), "title whole, tab half");
    begin("tab room");
    ink_header_tab(&C, "Accounts", L); // 45 px
    expect(!shown("Accounts"), "gap kept");
    allow_cut = 0;
    begin("verdict text whole");
    ink_verdict_text(&C, 60, 48, "Overwrite", NULL, NULL);
    ink_verdict_text(&C, 60, 42, NULL, "Overwrite", "Overwrite");
    begin("keys whole");
    ink_keys(&C, "Back", NULL, "Format card now");
    begin("keys whole");
    ink_keys(&C, "OK", "Read again", "OK");
    begin("footer whole");
    ink_footer(&C, "Gen1 OTP1? OTP2? MF3 TP? ?"); // 128 px, the widest there can be
    begin("tab whole");
    ink_header_tab(&C, "Filter Scout", "Guide");
    // The real flows must fit whole
    begin("keys whole");
    ink_keys(&C, "Cancel", NULL, "Delete");
    begin("keys whole");
    ink_keys(&C, "Back", "Again", "More");
    // Down is wide at the top, Up at the bottom, OK is round, Left and Back have no mark
    for(int k = 0; k <= InputKeyMAX; k++) {
        begin("hold whole");
        ink_keys_hold_on(&C, k, "Overwrite", 0);
        expect(shown("Hold: Overwrite"), "label");
        // Right's arrow ends the label instead
        expect(
            (pixel(121, 54) && pixel(124, 57) && !pixel(124, 54)) == (k == InputKeyRight),
            "right arrow");
        if(k == InputKeyRight) continue;
        expect(pixel(49, 55) == (k == InputKeyDown), "wide top");
        expect(pixel(49, 58) == (k == InputKeyUp || k == InputKeyOk), "wide bottom");
        expect(pixel(52, 54) == (k == InputKeyOk), "round");
    }
    // Every state a list can be in, then any move or shrink: selection visible, no blank rows
    now = "list";
    for(int from = 0; from < 12; from++)
        for(int off = 0; off < 12; off++)
            for(int n = 0; n < 12; n++)
                for(int d = -13; d < 14; d++) {
                    InkList l = {from, off};
                    ink_list_move(&l, d, n, 4);
                    const int most = n > 4 ? n - 4 : 0; // the furthest the list may scroll
                    if(l.selected < l.offset || l.selected >= l.offset + 4 || l.offset > most)
                        bad("bad state", "");
                    if(!n) continue;
                    // Walk there one step at a time, from where the shrunk list put us
                    int at = from < n ? from : n - 1;
                    for(int k = abs(d); k; k--)
                        at = d > 0 ? (at + 1) % n : (at + n - 1) % n;
                    if(l.selected != at) bad("wrong move", "");
                    const int top = off < most ? off : most;
                    if(at >= top && at < top + 4 && l.offset != top)
                        bad("scrolled for nothing", "");
                }
    InkList end = {9, 6};
    ink_list_move(&end, 0, 8, 4);
    now = "list";
    expect(end.selected == 7 && end.offset == 4, "last item deleted");
    InkHold h = {0};
    now = "hold timer";
    expect(ink_hold_progress(&h, 5000) == 0, "idle");
    ink_hold_set(&h, true, 4294967000u);
    expect(ink_hold_progress(&h, 4294967000u) == 0, "start");
    expect(ink_hold_progress(&h, 304) == .5f, "half, across tick wrap");
    expect(ink_hold_progress(&h, 904) == 1, "full");
    ink_hold_set(&h, false, 0);
    expect(ink_hold_progress(&h, 9999) == 0, "released");
    ink_hold_set(&h, true, 9999);
    expect(ink_hold_progress(&h, 9999) == 0, "second press");
}
int main(int argc, char** argv) {
    uint8_t h;
    u8g2_SetupDisplay(&C.fb, disp, nop, nop, nop);
    uint8_t* buf = u8g2_m_16_8_f(&h);
    u8g2_SetupBuffer(&C.fb, buf, h, u8g2_ll_hvline_vertical_top_lsb, U8G2_R0);
    if(argc > 2) { // print glyph widths, for tools that measure other apps' strings
        for(int f = 0; f < 3; f++) {
            canvas_set_font(&C, f);
            for(int g = 32; g < 127; g++)
                printf("%d ", u8g2_GetGlyphWidth(&C.fb, g));
            puts("");
        }
        return 0;
    }
    int frames = 0;
    for(int s = 0; s < ink_screens_count; s++) {
        char f[300];
        snprintf(f, 300, "%s/%02d_%s.raw", argv[1], s, ink_screens[s].id);
        FILE* o = fopen(f, "wb");
        if(!o) {
            perror(f);
            return 2;
        }
        for(int p = 0; p < FRAMES; p++, frames++) {
            begin(ink_screens[s].id);
            ink_screens[s].draw(&C, p);
            int ink = 0;
            for(int i = 0; i < 1024; i++)
                ink += __builtin_popcount(u8g2_GetBufferPtr(&C.fb)[i]);
            if(ink < 200) bad("almost blank", "");
            fwrite(u8g2_GetBufferPtr(&C.fb), 1, 1024, o);
        }
        fclose(o);
    }
    stress();
    now = "screens";
    if(!ink_screens_count) bad("none", "");
    printf("%d screens, %d frames, %d failures\n", ink_screens_count, frames, fails);
    return fails != 0;
}
