# Changelog

Ink follows [Semantic Versioning](https://semver.org). See "Versions" in the README for what counts as breaking.

## 1.2.0 - 2026-12-29

For holds that don't belong on Right. Nothing in 1.1.0 changed, so updating is safe.

- `ink_keys_hold_on`: the hold bar for OK, Up or Down as well. `ink_keys_hold` still draws it for Right
- New rule: when a normal action comes with a warning, like a write that will leave a part out, hold OK. What deletes, wipes or can't be undone stays on Right
- The gallery has a "Write?" screen with a hold on OK
- `ink.h` includes `input/input.h`. A PC preview with its own copy of the headers needs that one too

## 1.1.0 - 2026-12-23

For apps that draw parts of their own. Nothing in 1.0.0 changed, so updating is safe.

- `ink_focus` marks a row of your own as selected: any icon, font, height or width
- `ink_verdict_text`: the text of a result without the badge, for a picture or an animation beside it
- `ink_header_tab`: a header that names the page Right opens
- `ink_footer`: one line under a rule, in place of the keys
- The repo has folders now: Ink is in `ink/`, the sample app in `gallery/`. Inside an app nothing moves. Run `ufbt launch` from `gallery/`
- The installer can also read 1.0.0, which had its files at the top of the repo, so apps on 1.0.0 can update
- The PC renderer has `canvas_draw_xbm`

## 1.0.0 - 2026-12-23

First release: header, keys, hold, dense rows, facts, big reading, gauge, busy bar, verdict, checks, pause sheet, wiring and trace.
