# Ink

The screens stock Flipper modules don't have, for apps that draw their own: two files in [`ink/`](ink), no assets, no allocation. The calls only draw on a `Canvas`, so they work in a `View` and in a bare `ViewPort`.

**Keep the stock modules where they fit.** Menus, settings, text input, file lists and plain yes/no questions belong to `Submenu`, `VariableItemList`, the inputs, the file browser and `DialogEx`. Use Ink for big readings, results, wiring, progress, pause menus, dense lists and holds.

| | | |
|---|---|---|
| <img src="docs/img/verdict.png" width="256" alt="verdict"> | <img src="docs/img/gps.png" width="256" alt="gps"> | <img src="docs/img/hold.gif" width="256" alt="hold"> |
| <img src="docs/img/wire.png" width="256" alt="wire"> | <img src="docs/img/scanner.png" width="256" alt="scanner"> | <img src="docs/img/list.png" width="256" alt="list"> |
| <img src="docs/img/dallas.png" width="256" alt="dallas"> | <img src="docs/img/pause.png" width="256" alt="pause"> | <img src="docs/img/trace.png" width="256" alt="trace"> |

**Docs:** [all screens](docs/screens.md), [rules](docs/rules.md), [redesigns of real apps](docs/redesigns.md), [for coding agents](AGENTS.md)

## Add it to an app

```sh
git clone https://github.com/DarkFlippers/flipper-ink
cd flipper-ink
git checkout v1.2.0   # the newest tag
python tools/install.py path/to/your/app
```

This copies [`ink/`](ink) into the app, where `ufbt` finds it. Then `#include "ink/ink.h"`.

To update, run `git fetch --tags`, check out the new tag and run the installer again. It stops if your copy was edited.

**Using a coding agent?** Give it this:

> Read https://github.com/DarkFlippers/flipper-ink/blob/main/AGENTS.md and follow it. Use Ink for the screens this app draws itself.

## Calls

[`ink.h`](ink/ink.h) documents every call. This draws a whole result screen:

```c
ink_header(canvas, "Dallas Tester", "24 reads");
ink_reading(canvas, 31, "117", "us tPDL");
ink_fact(canvas, 2, 41, 72, "Range", "117-117");
ink_check(canvas, 2, 62, InkGlyphCheck, "Family 01");
ink_check(canvas, 75, 62, InkGlyphCheck, "CRC ok");
```

| For | Calls |
|---|---|
| Top and bottom of the screen | `ink_header`, `ink_header_adjust`, `ink_header_tab`, `ink_keys`, `ink_footer` |
| Values | `ink_reading`, `ink_fact`, `ink_gauge`, `ink_trace` |
| Results and progress | `ink_verdict`, `ink_verdict_text`, `ink_check`, `ink_busy` |
| Lists | `ink_list_move`, `ink_row`, `ink_focus`, `ink_scrollbar` |
| Hold to confirm | `ink_hold_set`, `ink_hold_progress`, `ink_keys_hold`, `ink_keys_hold_on` |
| Wiring | `ink_wire`, `ink_wire_all` |
| Building blocks | `ink_sheet`, `ink_glyph`, `ink_str_fit` |

[`gallery/screens.c`](gallery/screens.c) has a working example of each pattern with sample data, and [screens](docs/screens.md) shows how they look.

## Make it yours

Ink's parts are ready-made, but a screen can mix them with your own drawing. Two calls are made for that:

- **`ink_focus`** marks any row of yours as selected. Draw the row in black, with your own icons, fonts and height, then invert it:

  ```c
  canvas_draw_icon(canvas, 3, y + 1, &I_tag_9x9);
  canvas_set_font(canvas, FontPrimary);
  ink_str_fit(canvas, 16, y + 9, "Test tag", 80);
  if(selected) ink_focus(canvas, 0, y, INK_W, INK_ROW_H);
  ```

- **`ink_verdict_text`** is the text of a result without its badge, so a picture or an animation of yours goes beside it.

| Own icons, a tab and a status line | Two-line rows | An animation beside the text |
|---|---|---|
| <img src="docs/img/icons.png" width="256" alt="icons"> | <img src="docs/img/accounts.png" width="256" alt="accounts"> | <img src="docs/img/art.png" width="256" alt="art"> |

Keep your own parts in your own files, never in the app's copy of `ink/`: updates replace it. When a second app needs the same part, suggest it here and it can move into Ink.

## Apps that use Ink

- [Dallas Tester](https://github.com/DarkFlippers/flipper-dallas-tester): the result and "Bus low" screens. The drawing is all in [`dallas_test_draw.c`](https://github.com/DarkFlippers/flipper-dallas-tester/blob/main/dallas_test_draw.c).
- [Varta](https://github.com/DarkFlippers/varta): the Read and Check Reader results, 16 outcomes on one screen. The drawing is in [`varta_result_draw.c`](https://github.com/DarkFlippers/varta/blob/main/varta_result_draw.c), and [`varta_result_view.c`](https://github.com/DarkFlippers/varta/blob/main/varta_result_view.c) shows how to put it in a `View` and handle the keys.
- [GPS](https://github.com/xMasterX/all-the-plugins/tree/dev/base_pack/gps_nmea_uart): the live reading, and what is wrong when there is none. The drawing is in [`gps_draw.c`](https://github.com/xMasterX/all-the-plugins/blob/dev/base_pack/gps_nmea_uart/gps_draw.c).
- [Sniffer Card](https://github.com/DarkFlippers/super-sniffer-card): the read, UID write and save results. [`sniffer_card_result_draw.c`](https://github.com/DarkFlippers/super-sniffer-card/blob/main/sniffer_card_result_draw.c) draws a verdict or a scrolling list of rows on the same screen.
- [Filter Scout](https://github.com/DarkFlippers/filter-scout): Ink around an app's own drawings. [`scout_menu.c`](https://github.com/DarkFlippers/filter-scout/blob/main/views/scout_menu.c) has rows with its own icons, a header tab and a status line, and [`scout_scan.c`](https://github.com/DarkFlippers/filter-scout/blob/main/views/scout_scan.c) an animation beside the text.

## Keys

> OK picks and runs. Right agrees to a risk. Left or Back gets you out.

| Screen | Left | OK | Right |
|---|---|---|---|
| Menu | - | opens the row, even "Delete" | the page its header tab names, if any |
| Something is lost or can't be undone | Cancel | nothing | Delete, Wipe, Forget |
| A normal action with a warning | Cancel | hold: Write | - |
| Result or running | Back | the main action: Again, Stop | More |

More in [rules](docs/rules.md), with pictures.

## Hold to confirm

Go by harm, not by count. **Press** Right for one file or record. **Hold** Right once for many files, a folder, a whole card, or a chip write that can't be reversed. Never hold per file, and don't make the hold longer for more files: show the count and size.

Hold **OK** for a normal action with a warning. `ink_keys_hold` draws the bar for Right, `ink_keys_hold_on` for the key you pass. See [which key to hold](docs/rules.md#which-key-to-hold).

```c
#define HOLD_KEY InputKeyRight // one name for both, so the label and the handler can't disagree
// in the draw callback
ink_keys_hold_on(canvas, HOLD_KEY, "Delete", ink_hold_progress(&hold, furi_get_tick()));
// in the input callback
if(event->key == HOLD_KEY && event->type == InputTypePress) ink_hold_set(&hold, true, furi_get_tick());
if(event->key == HOLD_KEY && event->type == InputTypeRelease) ink_hold_set(&hold, false, 0);
// when the question opens or closes, so an old press can't count
ink_hold_set(&hold, false, 0);
// on a timer, about 20 times a second, then redraw
if(ink_hold_progress(&hold, furi_get_tick()) >= 1.f) { ink_hold_set(&hold, false, 0); /* delete */ }
```

## See it

- On a Flipper: `cd gallery`, then `ufbt launch` runs Ink Gallery, the sample app. Up and Down change the screen, OK pauses. On "Delete folder?" hold Right, on "Write?" hold OK; nothing is deleted or written.
- On a PC: `sh host/build.sh` renders every screen with the firmware's own u8g2 and fonts. It fails on text that is cut, overlapping, off screen or over graphics, and stresses the calls with empty and very long text. Needs gcc and a firmware checkout (`FW=`). `python host/png.py host/out` makes a contact sheet, and needs Pillow. For your own app's screens, see "Look at an app's screens on a PC" in `AGENTS.md`.

## What is where

| Folder | What it is |
|---|---|
| [`ink/`](ink) | Ink itself: the only folder an app needs |
| [`gallery/`](gallery) | the sample app, with every screen |
| [`host/`](host) | the PC renderer and its checks |
| [`tools/`](tools) | the installer |
| [`docs/`](docs) | screens, rules and redesigns |

## Versions

Ink follows [SemVer](https://semver.org). The git tag is `v` plus `INK_VERSION`, for example `v1.0.0`; the installer depends on it.

| Part | Raised when |
|---|---|
| Major | a call or type is changed (including a new struct field), an enum value is changed or removed, a key changes meaning, or the header, body or keys move |
| Minor | a call or an enum value is added (always last, so give a `switch` a `default`), or an existing part looks different in the same space |
| Patch | a bug is fixed |

Apps carry their own copy, so a release changes nothing until an app updates and is rebuilt. To hear about releases, use **Watch > Custom > Releases** on GitHub.

MIT license. The full text is at the end of `ink.c`, so copying the two files is enough.
