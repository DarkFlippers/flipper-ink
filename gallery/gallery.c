// Ink Gallery: Up and Down (or Left and Right) walk the screens, OK pauses the motion, Back leaves.
// On a hold screen the key it names is the real thing: keep it down to fill the bar.
#include "screens.h"

#include <furi.h>
#include <gui/gui.h>
#include <gui/view_dispatcher.h>
#include <string.h>

typedef struct {
    uint8_t screen;
    uint32_t ticks;
    uint32_t phase;
    bool paused;
    InkHold hold;
} GalleryModel;

typedef struct {
    ViewDispatcher* dispatcher;
    View* view;
} Gallery;

// The key that fills the bar on this screen, or InputKeyMAX when there is no bar
static InputKey gallery_hold_key(const GalleryModel* model) {
    const char* id = ink_screens[model->screen].id;
    if(strcmp(id, "hold") == 0) return InputKeyRight;
    if(strcmp(id, "hold_ok") == 0) return INK_SCREEN_HOLD_OK_KEY;
    return InputKeyMAX;
}

static void gallery_draw(Canvas* canvas, void* data) {
    const GalleryModel* model = data;
    canvas_clear(canvas);
    ink_screens[model->screen].draw(canvas, model->phase);
}

static bool gallery_input(InputEvent* event, void* context) {
    Gallery* gallery = context;
    bool holding = false;
    with_view_model(
        gallery->view,
        GalleryModel * model,
        {
            holding = event->key == gallery_hold_key(model);
            if(holding && (event->type == InputTypePress || event->type == InputTypeRelease)) {
                ink_hold_set(&model->hold, event->type == InputTypePress, furi_get_tick());
            }
        },
        holding);
    if(holding) return true;
    if(event->type != InputTypeShort && event->type != InputTypeRepeat) return false;
    int32_t step = 0;
    if(event->key == InputKeyRight || event->key == InputKeyDown) step = 1;
    if(event->key == InputKeyLeft || event->key == InputKeyUp) step = ink_screens_count - 1;
    const bool pause = event->key == InputKeyOk && event->type == InputTypeShort;
    if(!step && !pause) return false;
    with_view_model(
        gallery->view,
        GalleryModel * model,
        {
            model->screen = (model->screen + step) % ink_screens_count;
            if(step) model->phase = model->ticks = 0;
            ink_hold_set(&model->hold, false, 0);
            if(pause) model->paused = !model->paused;
        },
        true);
    return true;
}

static void gallery_tick(void* context) {
    Gallery* gallery = context;
    bool moved = false;
    with_view_model(
        gallery->view,
        GalleryModel * model,
        {
            // Redraw only when the picture changes
            const uint32_t before = model->phase;
            if(gallery_hold_key(model) != InputKeyMAX) {
                model->phase =
                    ink_hold_progress(&model->hold, furi_get_tick()) * INK_SCREEN_HOLD_FULL;
            } else if(!model->paused) {
                model->phase = ++model->ticks / 2;
            }
            moved = model->phase != before;
        },
        moved);
}

static bool gallery_back(void* context) {
    Gallery* gallery = context;
    view_dispatcher_stop(gallery->dispatcher);
    return true;
}

int32_t ink_gallery_app(void* p) {
    UNUSED(p);
    Gallery gallery;
    Gui* gui = furi_record_open(RECORD_GUI);
    gallery.dispatcher = view_dispatcher_alloc();
    gallery.view = view_alloc();
    view_allocate_model(gallery.view, ViewModelTypeLocking, sizeof(GalleryModel));
    view_set_context(gallery.view, &gallery);
    view_set_draw_callback(gallery.view, gallery_draw);
    view_set_input_callback(gallery.view, gallery_input);
    view_dispatcher_set_event_callback_context(gallery.dispatcher, &gallery);
    view_dispatcher_set_navigation_event_callback(gallery.dispatcher, gallery_back);
    view_dispatcher_set_tick_event_callback(gallery.dispatcher, gallery_tick, 50);
    view_dispatcher_add_view(gallery.dispatcher, 0, gallery.view);
    view_dispatcher_attach_to_gui(gallery.dispatcher, gui, ViewDispatcherTypeFullscreen);
    view_dispatcher_switch_to_view(gallery.dispatcher, 0);
    view_dispatcher_run(gallery.dispatcher);
    view_dispatcher_remove_view(gallery.dispatcher, 0);
    view_free(gallery.view);
    view_dispatcher_free(gallery.dispatcher);
    furi_record_close(RECORD_GUI);
    return 0;
}
