# Ink: instructions for coding agents

Ink is two C files, `ink.c` and `ink.h`, that draw the Flipper Zero screens stock modules don't have. `ink.h` documents every call, `screens.c` has a working example of each pattern, and `docs/screens.md` shows what each one looks like and when to use it. For a real app, see "Apps that use Ink" in `README.md`.

## Using Ink in an app

1. **Decide whether the screen needs Ink.** Keep `Submenu`, `VariableItemList`, `DialogEx`, `TextInput`, the file browser and `Widget` wherever they already do the job. Use Ink for screens the app draws itself: readings, results, wiring, progress, pause menus, dense lists, holds. Don't convert a stock screen unless the user asks.
2. **Install it:** clone this repo, check out the newest `v*` tag, then run `python tools/install.py <app folder>`. It writes `ink/ink.c` and `ink/ink.h` into the app. `ufbt` compiles them if `application.fam` has no `sources`, or has `"*.c"` or `"*.c*"` in it: those match subfolders too. Only if `sources` names files one by one, add `"ink/*.c"`.
3. **List what the old screen has** before you redraw it: every value, unit, action, key and picture. Values, units, actions and keys must all still be there. Ask before removing a picture or its file. If something can't fit, tell the user; never drop it silently.
4. **Copy the closest pattern** from `screens.c` and replace the sample data. Keep the drawing in a function that takes only a `Canvas*` and plain values, so it can be rendered on a PC.
5. **Update what names the old labels:** help and About text, the README. Tell the user which screenshots are now out of date.
6. **Build with `ufbt`, then look at the screen** on a Flipper or in the renderer. Check the longest real values, not only typical ones. If you couldn't look, say so.

### Rules

- **OK picks and runs. Right agrees to a risk. Left or Back gets you out.**
- On a risky question use `ink_keys(canvas, "Cancel", NULL, "Delete")`, and ignore OK in the input handler. A menu row still opens with OK, even "Delete".
- One file or record: press Right. Many files, a folder, a whole card or a permanent chip write: one hold of Right for the whole batch, with `ink_keys_hold` and `InkHold`. Never one hold per file.
- Ink only draws. A label does nothing until the app handles that key, so every key you draw needs a handler, and Back must work on every screen.
- In the app's own drawing, keep solid black for keys and the focused row. Show state with `InkGlyphCheck`, `InkGlyphCross` or `InkGlyphUnknown`.
- One big value per screen. Errors say what to do next.
- Text is ASCII only: write "deg" and "us". `ink_reading` takes only digits and `. : - +`; put the unit in `unit`.
- Draw callbacks only draw. No waiting, allocation, file or radio work there.
- Redraw about 20 times a second during a hold, and 10 for `ink_busy`. Advance counters on the timer, not in the draw callback.
- When a hold completes, reset it first and act after. Also reset it whenever its screen opens or closes.
- Pass `furi_hal_rtc_is_flag_set(FuriHalRtcFlagHandOrient)` as `flipped` to `ink_wire`.

### Look at an app's screens on a PC

Needs gcc, Python with Pillow, and a firmware checkout. Outside the app, write a C file shaped like the end of `screens.c`: include `screens.h` and the app's drawing functions, call them with sample and worst-case values, and list them in `ink_screens[]` with `ink_screens_count`. Then run, from the Ink repo:

```sh
FW=/path/to/firmware SCREENS=/path/to/that_file.c sh host/build.sh
python host/png.py host/out
```

It must end with `0 failures`. Open `host/out/sheet.png` and look at it. The sheet shows one moment of each screen (phase 15), so give every worst case its own entry. Only the calls in `host/shim/gui/canvas.h` exist there: no icons, `elements_*`, `View`, timers or storage.

### Don't edit the app's copy

Never change `ink/ink.c` or `ink/ink.h` inside an app: the next update would lose it. Put app-specific drawing in the app's own files. If Ink itself is wrong or lacks something, tell the user and suggest an issue here.

### Updating

Read `CHANGELOG.md` from the app's version (`INK_VERSION` in its `ink.h`) to the new one, update this clone (`git fetch --tags`, check out the newest `v*` tag), then run `tools/install.py` again. It stops if the copy was edited; show the user those edits before using `--force`. A new major version needs code changes, so ask first. Rebuild, look at every Ink screen, and raise the app's `fap_version` if the user is releasing it.

## Changing Ink itself

- `sh host/build.sh` must end with `0 failures`, and `ufbt` must build without warnings. The first needs gcc and a firmware checkout: `FW=<path>`.
- A new pattern needs a real app that uses it, an example in `screens.c`, and a stress case in `host/render.c`.
- No allocation, no assets, no state beyond what the caller passes in.
- After a visible change run `python host/png.py host/out --update` and look at the changed pictures in `docs/img`. `--check` must pass before a commit.
- Every change gets a line in `CHANGELOG.md`. Choose the version by "Versions" in `README.md`, and tag it `v` plus `INK_VERSION`: the installer depends on that. `fap_version` in `application.fam` takes only major.minor.
- Don't tag, push or release unless the user asks.
