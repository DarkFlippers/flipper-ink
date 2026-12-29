#pragma once
#include "../ink/ink.h"

#define INK_SCREEN_HOLD_FULL   (20) // the phase where the bar of a hold screen is full
#define INK_SCREEN_HOLD_OK_KEY InputKeyOk // one name for the label and the handler of "hold_ok"

typedef struct {
    const char* id;
    const char* app; // the app it redesigns, or what it shows
    void (*draw)(Canvas* canvas, uint32_t phase); // phase counts up, about 10 a second
} InkScreen;
extern const InkScreen ink_screens[];
extern const uint8_t ink_screens_count;
