# Ink: instructions for coding agents

Ink is two C files, `ink/ink.c` and `ink/ink.h`, that draw the Flipper Zero screens stock modules don't have. `ink.h` documents every call, `gallery/screens.c` has a working example of each pattern, and `docs/screens.md` shows what each one looks like and when to use it. For a real app, see "Apps that use Ink" in `README.md`.

## Using Ink in an app

1. **Decide whether the screen needs Ink.** Keep `Submenu`, `VariableItemList`, `DialogEx`, `TextInput`, the file browser and `Widget` wherever they already do the job. Use Ink for screens the app draws itself: readings, results, wiring, progress, pause menus, dense lists, holds. Don't convert a stock screen unless the user asks.
2. **Install it:** clone this repo, check out the newest `v*` tag, then run `python tools/install.py <app folder>`. It writes `ink/ink.c` and `ink/ink.h` into the app. `ufbt` compiles them if `application.fam` has no `sources`, or has `"*.c"` or `"*.c*"` in it: those match subfolders too. Only if `sources` names files one by one, add `"ink/*.c"`.
3. **List what the old screen has** before you redraw it: every value, unit, action, key and picture. Values, units, actions and keys must all still be there. Ask before removing a picture or its file. If something can't fit, tell the user; never drop it silently.
4. **Copy the closest pattern** from `gallery/screens.c` and replace the sample data. Keep the drawing in a function that takes only a `Canvas*` and plain values, so it can be rendered on a PC.
5. **Update what names the old labels:** help and About text, the README. Tell the user which screenshots are now out of date.
6. **Build with `ufbt`, then look at the screen** on a Flipper or in the renderer. Check the longest real values, not only typical ones. If you couldn't look, say so.

### Rules

- **OK picks and runs. Right agrees to a risk. Left or Back gets you out.**
- When something will be lost or can't be undone, use `ink_keys(canvas, "Cancel", NULL, "Delete")`, and ignore OK in the input handler. A menu row still opens with OK, even "Delete".
- One file or record: press Right. Many files, a folder, a whole card or a permanent chip write: one hold of Right for the whole batch, with `ink_keys_hold` and `InkHold`. Never one hold per file.
- An action that runs with OK, but now comes with a warning, like a write that will leave a part out: hold OK, with `ink_keys_hold_on(canvas, InputKeyOk, ...)`. A short press must not run it: act only when `ink_hold_progress` reaches 1. What deletes, wipes or can't be undone stays on Right, warning or not. Use one constant for the key you draw and the key you handle, and never pass Left or Back.
- Ink only draws. A label does nothing until the app handles that key, so every key you draw needs a handler, and Back must work on every screen.
- In the app's own drawing, keep solid black for keys and the focused row. Show state with `InkGlyphCheck`, `InkGlyphCross` or `InkGlyphUnknown`. A small status label that can't be selected may be filled too.
- A tab in the header (`ink_header_tab`) names a page that Right opens. Never put a risky action there.
- One big value per screen. Errors say what to do next.
- Text is ASCII only: write "deg" and "us". `ink_reading` takes only digits and `. : - +`; put the unit in `unit`.
- Draw callbacks only draw. No waiting, allocation, file or radio work there.
- Redraw about 20 times a second during a hold, and 10 for `ink_busy`. Advance counters on the timer, not in the draw callback.
- When a hold completes, reset it first and act after. Also reset it whenever its screen opens or closes.
- Pass `furi_hal_rtc_is_flag_set(FuriHalRtcFlagHandOrient)` as `flipped` to `ink_wire`.

### When Ink has no part for it

Try these in order:

1. **A row with the app's own icon, font or height:** draw it in black, then call `ink_focus` on the selected one, once and last. Don't set `ColorWhite` yourself. See `s_icons` and `s_accounts` in `gallery/screens.c`.
2. **A picture or an animation beside text:** draw it, then `ink_verdict_text` with the x and width that are left. See `s_art`.
3. **Anything else:** draw it with `canvas_*` in the app's own file, between Ink's header and keys. The rules above still hold.

Keep the app's own pictures and animations when you move it to Ink.

### Look at an app's screens on a PC

Needs gcc, Python with Pillow, and a firmware checkout. Outside the app, write a C file shaped like the end of `gallery/screens.c`: include `screens.h` and the app's drawing functions, call them with sample and worst-case values, and list them in `ink_screens[]` with `ink_screens_count`. Then run, from the Ink repo:

```sh
FW=/path/to/firmware SCREENS=/path/to/that_file.c sh host/build.sh
python host/png.py host/out
```

It must end with `0 failures`. Open `host/out/sheet.png` and look at it. The sheet shows one moment of each screen (phase 15), so give every worst case its own entry. Only the calls in `host/shim/gui/canvas.h` exist there: `canvas_draw_xbm` but no `canvas_draw_icon`, no `elements_*`, `View`, timers or storage. If a screen draws the app's icons, look at it on a Flipper, or give the preview file its own `Icon` type and `canvas_draw_icon`, which draws a frame of the same size.

### Don't edit the app's copy

Never change `ink/ink.c` or `ink/ink.h` inside an app: the next update would lose it. Put app-specific drawing in the app's own files. If Ink itself is wrong or lacks something, tell the user and suggest an issue here.

### Updating

Read `CHANGELOG.md` from the app's version (`INK_VERSION` in its `ink.h`) to the new one, update this clone (`git fetch --tags`, check out the newest `v*` tag), then run `tools/install.py` again. It stops if the copy was edited; show the user those edits before using `--force`. A new major version needs code changes, so ask first. Rebuild, look at every Ink screen, and raise the app's `fap_version` if the user is releasing it.

## Changing Ink itself

- `sh host/build.sh` must end with `0 failures`, and `ufbt` in `gallery/` must build without warnings. The first needs gcc and a firmware checkout: `FW=<path>`.
- A new part needs two real apps that would use it, an example in `gallery/screens.c`, and a stress case in `host/render.c`. Until then it belongs in the app.
- Only what every app gets goes in `ink/`. The gallery includes it from there (`gallery/ink_sdk.c`), so there is one copy.
- No allocation, no assets, no state beyond what the caller passes in.
- After a change in `tools/`, commit it and run `sh tools/test_install.sh`. It needs the `v1.0.0` tag.
- After a visible change run `python host/png.py host/out --update` and look at the changed pictures in `docs/img`. `--check` must pass before a commit.
- Every change gets a line in `CHANGELOG.md`. Choose the version by "Versions" in `README.md`, and tag it `v` plus `INK_VERSION`: the installer depends on that. `fap_version` in `gallery/application.fam` takes only major.minor.
- Don't tag, push or release unless the user asks.
