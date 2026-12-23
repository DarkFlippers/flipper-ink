"""Turn the raw frames into a contact sheet: png.py <out dir> [--check | --update]

--check   fail if a screen no longer looks like its picture in docs/img
--update  redraw those pictures
"""
import sys
from pathlib import Path

from PIL import Image, ImageDraw

out = Path(sys.argv[1])
mode = sys.argv[2] if len(sys.argv) > 2 else ""
docs = Path(__file__).resolve().parent.parent / "docs" / "img"
FG, BG = (0, 0, 0), (255, 130, 0)
PHASE = 15  # the moment shown
SIZE = (384, 192)


def frame(path, at):
    buf = path.read_bytes()[at * 1024 :][:1024]
    im = Image.new("RGB", (128, 64), BG)
    px = im.load()
    for y in range(64):
        for x in range(128):
            if buf[(y // 8) * 128 + x] >> (y % 8) & 1:
                px[x, y] = FG
    return im.resize(SIZE, 0)


picks = sorted(out.glob("*.raw"))
sheet = Image.new("RGB", (3 * 396, ((len(picks) + 2) // 3) * 212), "white")
draw = ImageDraw.Draw(sheet)
changed = []
for i, path in enumerate(picks):
    name = path.stem[3:]
    im = frame(path, PHASE)
    x, y = i % 3 * 396, i // 3 * 212
    draw.text((x + 4, y + 2), name, fill="black")
    sheet.paste(im, (x + 4, y + 15))
    old = docs / f"{name}.png"
    if mode and (not old.is_file() or Image.open(old).convert("RGB").tobytes() != im.tobytes()):
        changed.append(name)
        if mode == "--update":
            im.quantize(2).save(old, optimize=True)
    if name == "hold" and mode == "--update":
        # Fill the bar, wait a moment, start again
        steps = [frame(path, p).quantize(2) for p in range(21)]
        times = [600] + [60] * 19 + [700]
        steps[0].save(docs / "hold.gif", save_all=True, append_images=steps[1:], duration=times, loop=0)
sheet.save(out / "sheet.png")
if mode:
    print(f"{len(changed)} of {len(picks)} pictures {'updated' if mode == '--update' else 'differ'}", *changed)
    sys.exit(mode == "--check" and bool(changed))
