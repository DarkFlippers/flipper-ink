// Example screens drawn with Ink, most of them redesigns of apps in the all-the-plugins pack.
// Sample data, real layouts: the gallery app and the PC renderer both draw exactly this.
#include "screens.h"
#include <math.h>
#include <stdio.h>
#include <furi.h>
#include <furi_hal.h>

static const InkWire avr[] = {
    {.pin = 1, .to = "5V", .optional = true},
    {.pin = 2, .to = "MOSI"},
    {.pin = 3, .to = "MISO"},
    {.pin = 4, .to = "CLOCK", .optional = true},
    {.pin = 5, .to = "SCK"},
    {.pin = 6, .to = "RESET"},
    {.pin = 9, .to = "3.3V"},
    {.pin = 11, .to = "GND"},
};

static void s_wire(Canvas* c, uint32_t p) {
    const uint8_t at = (p / 8) % COUNT_OF(avr);
    char t[24];
    snprintf(
        t,
        sizeof(t),
        "%s%u of %u",
        avr[at].optional ? "optional, " : "",
        at + 1,
        (unsigned)COUNT_OF(avr));
    ink_header(c, "AVR wiring", t);
    ink_wire(c, avr, COUNT_OF(avr), at, furi_hal_rtc_is_flag_set(FuriHalRtcFlagHandOrient));
    ink_keys(c, "Prev", "All", "Next");
}
static void s_wire_all(Canvas* c, uint32_t p) {
    UNUSED(p);
    ink_header(c, "AVR wiring", "(optional)");
    ink_wire_all(c, avr, COUNT_OF(avr));
    ink_keys(c, "Back", "One by one", NULL);
}
static void s_scanner(Canvas* c, uint32_t p) {
    ink_header_adjust(c, "Scanning", "Limit -70");
    ink_reading(c, 33, "434.69", "MHz");
    ink_gauge(c, 2, 41, 80, .28f + .04f * (p % 3), .5f);
    canvas_set_font(c, FontSecondary);
    canvas_draw_str_aligned(c, 126, 48, AlignRight, AlignBottom, "-93 dBm");
    ink_keys(c, "Lower", "Stop", "Higher");
}
static void s_gps(Canvas* c, uint32_t p) {
    UNUSED(p);
    ink_header(c, "GPS", "7 sats, 14:02:11 UTC");
    ink_reading(c, 31, "42.6", "km/h");
    ink_fact(c, 2, 41, 124, "Latitude", "50.450001");
    ink_fact(c, 2, 51, 124, "Longitude", "30.523333");
    ink_fact(c, 2, 61, 54, "Alt", "179 m");
    ink_fact(c, 64, 61, 62, "Course", "214 deg");
}
static void s_distance(Canvas* c, uint32_t p) {
    UNUSED(p);
    ink_header(c, "Distance", "Echo 1003 us");
    ink_reading(c, 38, "17.2", "cm");
    ink_keys(c, "Back", "Measure", NULL);
}
static void s_file(Canvas* c, uint32_t p) {
    UNUSED(p);
    ink_header(c, "Send this file?", "38 KB");
    ink_glyph(c, 2, 20, InkGlyphFile);
    canvas_set_font(c, FontPrimary);
    ink_str_fit(c, 15, 28, "flipper_share.fap", 112);
    canvas_set_font(c, FontSecondary);
    ink_str_fit(c, 15, 39, "in apps/Sub-GHz", 112);
    ink_str_fit(c, 15, 49, "Takes about 0:56", 112);
    ink_keys(c, "Back", "Send", NULL);
}
static void s_progress(Canvas* c, uint32_t p) {
    const uint8_t pct = (42 + p) % 101;
    char t[8];
    snprintf(t, sizeof(t), "%u", pct);
    ink_header(c, "Receiving", "38 KB");
    ink_reading(c, 33, t, "%");
    ink_gauge(c, 2, 38, 124, pct / 100.f, -1.f);
    ink_fact(c, 2, 59, 124, "flipper_share.fap", "0:31 left");
}
static void s_waiting(Canvas* c, uint32_t p) {
    ink_header(c, "Waiting for a sender", NULL);
    ink_busy(c, 2, 18, 124, p);
    canvas_set_font(c, FontSecondary);
    canvas_draw_str(c, 2, 36, "On the other Flipper: Send,");
    canvas_draw_str(c, 2, 46, "then choose a file");
    ink_keys(c, "Back", NULL, NULL);
}
static void s_verdict(Canvas* c, uint32_t p) {
    UNUSED(p);
    ink_header(c, "Check reader", NULL);
    ink_verdict(c, InkGlyphCheck, "Varta reader", "Protected mode", NULL);
    ink_keys(c, "Back", "Again", "More");
}
static void s_error(Canvas* c, uint32_t p) {
    UNUSED(p);
    ink_header(c, "UHF RFID", NULL);
    ink_verdict(c, InkGlyphCross, "No module", "Check TX and RX,", "then the 5V wire");
    ink_keys(c, "Back", "Retry", "Skip");
}
static void s_dallas(Canvas* c, uint32_t p) {
    UNUSED(p);
    ink_header(c, "Dallas Tester", "24 reads");
    ink_reading(c, 31, "117", "us tPDL");
    ink_fact(c, 2, 41, 72, "Range", "117-117");
    ink_fact(c, 80, 41, 46, "Jitter", "0");
    ink_fact(c, 2, 51, 72, "tPDH", "30 us");
    ink_check(c, 2, 62, InkGlyphCheck, "Family 01");
    ink_check(c, 75, 62, InkGlyphCheck, "CRC");
}
static void s_confirm(Canvas* c, uint32_t p) {
    UNUSED(p);
    ink_header(c, "Delete task?", NULL);
    ink_verdict(c, InkGlyphUnknown, "Fix the antenna", "2 h 15 min tracked", NULL);
    ink_keys(c, "Cancel", NULL, "Delete");
}
static void s_hold(Canvas* c, uint32_t p) {
    ink_header(c, "Delete folder?", "3.1 MB");
    ink_verdict(c, InkGlyphUnknown, "subghz/old", "24 files inside", "No way to undo");
    ink_keys_hold(c, "Delete", (p % 24) / (float)INK_SCREEN_HOLD_FULL);
}
static void s_hold_ok(Canvas* c, uint32_t p) {
    ink_header(c, "Write?", "UID 04 5E 21 9A");
    ink_glyph(c, 2, 17, InkGlyphFile);
    canvas_set_font(c, FontPrimary);
    ink_str_fit(c, 15, 26, "office_badge.nfc", 111);
    ink_check(c, 2, 37, InkGlyphUnknown, "No key for 1 sector");
    ink_check(c, 2, 48, InkGlyphUnknown, "4 blocks won't be written");
    ink_keys_hold_on(c, INK_SCREEN_HOLD_OK_KEY, "Write", (p % 24) / (float)INK_SCREEN_HOLD_FULL);
}
static void s_list(Canvas* c, uint32_t p) {
    static const struct {
        const char* name;
        const char* value;
        InkGlyph glyph;
    } r[] = {
        {"EMU", "x5", InkGlyphCheck},
        {"Gen1", "not run", InkGlyphCross},
        {"OTP 1", "", InkGlyphUnknown},
        {"OTP 2", "", InkGlyphUnknown},
        {"MF3", "x1", InkGlyphCheck}};
    InkList list = {0};
    const uint16_t count = COUNT_OF(r);
    ink_list_move(&list, p / 8, count, INK_ROWS);
    ink_header(c, "Results", "5 polls, 2 full");
    for(uint8_t i = 0; i < INK_ROWS && list.offset + i < count; i++) {
        const uint16_t at = list.offset + i;
        ink_row(c, i, at == list.selected, r[at].glyph, r[at].name, r[at].value, count > INK_ROWS);
    }
    ink_scrollbar(c, &list, count, INK_ROWS);
}
// An app's own row icons: 9x9, one bit per pixel, two bytes per row. On a Flipper canvas_draw_icon
// works too; the PC renderer has only canvas_draw_xbm
// clang-format off
static const uint8_t icon_tag[]  = {0x00, 0, 0xFE, 0, 0x01, 1, 0x0D, 1, 0x0D, 1, 0x01, 1, 0xFE, 0, 0x00, 0, 0x00, 0};
static const uint8_t icon_scan[] = {0x38, 0, 0x44, 0, 0x82, 0, 0x11, 1, 0x39, 1, 0x11, 1, 0x82, 0, 0x44, 0, 0x38, 0};
static const uint8_t icon_list[] = {0x00, 0, 0xFD, 1, 0x00, 0, 0x00, 0, 0xFD, 1, 0x00, 0, 0x00, 0, 0xFD, 1, 0x00, 0};
// clang-format on

// Rows of the app's own: icons Ink doesn't have, and bold labels
static void s_icons(Canvas* c, uint32_t p) {
    static const struct {
        const uint8_t* icon;
        const char* label;
        const char* value;
    } r[] = {
        {icon_scan, "Scan reader", ""},
        {icon_tag, "Test tag", "OTP 2"},
        {icon_list, "Results", "5"}};
    const uint8_t selected = p / 8 % COUNT_OF(r);
    ink_header_tab(c, "Filter Scout", "Guide");
    for(uint8_t i = 0; i < COUNT_OF(r); i++) {
        const int32_t y = INK_BODY_Y + i * INK_ROW_H;
        canvas_draw_xbm(c, 3, y + 1, 9, 9, r[i].icon);
        canvas_set_font(c, FontPrimary);
        ink_str_fit(c, 16, y + 9, r[i].label, 70);
        canvas_set_font(c, FontSecondary);
        canvas_draw_str_aligned(c, 124, y + 9, AlignRight, AlignBottom, r[i].value);
        if(i == selected) ink_focus(c, 0, y, INK_W, INK_ROW_H);
    }
    ink_footer(c, "Last scan: 5 polls, 2 full");
}
// Rows of another height: ink_focus takes any
static void s_accounts(Canvas* c, uint32_t p) {
    static const char* const r[][2] = {
        {"example.com", "alex@example.com"},
        {"example.org", "work account"},
        {"example.net", "alex"}};
    const uint8_t rows = 2;
    const int32_t height = 24;
    InkList list = {0};
    ink_list_move(&list, p / 8, COUNT_OF(r), rows);
    char at[12];
    snprintf(at, sizeof(at), "%u of %u", list.selected + 1, (unsigned)COUNT_OF(r));
    ink_header(c, "Passkeys", at);
    for(uint8_t i = 0; i < rows; i++) {
        const uint16_t n = list.offset + i;
        const int32_t y = INK_BODY_Y + i * height;
        canvas_set_font(c, FontPrimary);
        ink_str_fit(c, 4, y + 10, r[n][0], 120);
        canvas_set_font(c, FontSecondary);
        ink_str_fit(c, 4, y + 20, r[n][1], 120);
        if(n == list.selected) ink_focus(c, 0, y, INK_W, height);
    }
}
// A picture of the app's own in place of the badge
static void s_art(Canvas* c, uint32_t p) {
    ink_header(c, "Scan reader", "Vizit");
    canvas_draw_rframe(c, 4, 17, 22, 32, 3);
    canvas_draw_rframe(c, 8, 21, 14, 7, 1);
    for(int32_t i = 0; i < 9; i++)
        canvas_draw_box(c, 9 + i % 3 * 5, 32 + i / 3 * 5, 2, 2);
    for(int32_t wave = 0; wave < (int32_t)(p / 4 % 4); wave++) {
        const int32_t x = 31 + wave * 6;
        canvas_draw_line(c, x, 29 - wave * 2, x + 2, 32 - wave * 2);
        canvas_draw_line(c, x + 2, 32 - wave * 2, x + 2, 34 + wave * 2);
        canvas_draw_line(c, x + 2, 34 + wave * 2, x, 37 + wave * 2);
    }
    ink_verdict_text(c, 60, 66, "Waiting", "Hold Flipper", "to the reader");
    ink_keys(c, "Back", "Stop", NULL);
}
static void s_pause(Canvas* c, uint32_t p) {
    static const char* const v[4][4] = {
        {"32", "8", "4", "2"}, {"8", "2", "2", ""}, {"4", "", "", ""}, {"", "", "", ""}};
    static const char* const m[] = {"Resume", "New game", "Save and exit"};
    canvas_set_font(c, FontPrimary);
    for(int32_t y = 0; y < 4; y++) {
        for(int32_t x = 0; x < 4; x++) {
            canvas_draw_frame(c, 1 + x * 15, 1 + y * 15, 16, 16);
            canvas_draw_str_aligned(c, 9 + x * 15, 13 + y * 15, AlignCenter, AlignBottom, v[y][x]);
        }
    }
    ink_fact(c, 70, 12, 57, "Score", "164");
    ink_fact(c, 70, 24, 57, "Moves", "28");
    ink_fact(c, 70, 36, 57, "Best", "748");
    const int32_t top = ink_sheet(c, 84, 42);
    for(int32_t i = 0; i < 3; i++) {
        canvas_draw_str(c, 29, top + 12 + i * INK_ROW_H, m[i]);
        if((int32_t)(p / 8 % 3) == i) ink_focus(c, 25, top + 3 + i * INK_ROW_H, 78, INK_ROW_H);
    }
}
static void s_trace(Canvas* c, uint32_t p) {
    float s[64];
    for(int32_t i = 0; i < 64; i++) {
        s[i] = .45f + .3f * sinf((i + p) * .35f) * sinf((i + p) * .11f) +
               ((i + p) % 17 == 0 ? .3f : 0.f);
    }
    ink_header(c, "Geiger", "79 per second");
    ink_reading(c, 31, "5303", "per minute");
    ink_trace(c, 34, 30, s, 64);
}

const InkScreen ink_screens[] = {
    {"wire", "AVR ISP", s_wire},
    {"wires", "AVR ISP", s_wire_all},
    {"scanner", "Radio Scanner", s_scanner},
    {"gps", "GPS", s_gps},
    {"distance", "Ultrasonic ping", s_distance},
    {"dallas", "Dallas Tester", s_dallas},
    {"verdict", "Varta", s_verdict},
    {"list", "Filter Scout", s_list},
    {"file", "Flipper Share", s_file},
    {"waiting", "Flipper Share", s_waiting},
    {"progress", "Flipper Share", s_progress},
    {"error", "UHF RFID", s_error},
    {"confirm", "Task Tracker", s_confirm},
    {"hold", "Whole folder", s_hold},
    {"hold_ok", "Write with a warning", s_hold_ok},
    {"pause", "2048", s_pause},
    {"trace", "Geiger", s_trace},
    {"icons", "Filter Scout", s_icons},
    {"accounts", "ZeroFIDO", s_accounts},
    {"art", "Filter Scout", s_art},
};
const uint8_t ink_screens_count = COUNT_OF(ink_screens);
