# Rules

## OK picks and runs. Right agrees to a risk. Left or Back gets you out.

The stock delete dialogs already use Right, and ignore OK. Ink does the same everywhere, so people can build a habit.

| A result: OK runs | A risk: Right agrees | A big loss: hold Right |
|---|---|---|
| <img src="img/verdict.png" width="256" alt="Back, Again, More"> | <img src="img/confirm.png" width="256" alt="Cancel, Delete"> | <img src="img/hold.gif" width="256" alt="The bar fills while Right is held"> |

- **In a menu,** OK opens the row, even if it says Delete. The question comes next.
- **On a risky question,** OK does nothing. Pressing OK twice can't confirm.
- **The Back key** works on every screen, whether or not a way out is drawn.
- **Labels** say what happens: "Delete", not "OK". Never name a key after another key: "Lower" on Left, not "Down".

## Press or hold?

Go by harm, not by count.

| What is lost | Key |
|---|---|
| Nothing: read, send, measure, try again | OK |
| One file or one record | press Right |
| Many files, a folder, a whole card, a permanent chip write | hold Right once, for all of it |

Never ask for one hold per file, and don't make the hold longer for more files. Show the number and the size instead.

## One big thing

<img src="img/gps.png" width="384" alt="One large reading and small facts">

One reading or one verdict per screen. The rest are small facts, label on the left and value on the right.

## Black means a key or the focused row

<img src="img/list.png" width="384" alt="One focused row, state shown with marks">

A black box looks like a button. Show state with a check, a cross or a question mark. In Ink the result badge, the header tab and the pins on the wiring map are the only other solid shapes. In your own drawing a status mark that can't be selected, like a row of chips, may be filled too.

## Errors say what to do next

<img src="img/error.png" width="384" alt="What failed, what to check, and three ways on">

Name what failed, then what to check. "Error 5" or a link to a repo doesn't help someone holding a Flipper.

## A redesign loses nothing

List every value, unit, action and key of the old screen first. All of them must be in the new one. Ask before you drop a picture.

## Layout

| Zone | y | What goes there |
|---|---|---|
| Header | 0-13 | title on the left, one short fact on the right, line at 13 |
| Body | 15-62 | four 12 px rows, or three above the keys |
| Keys or footer | 52-63 | keys drawn like the stock buttons, or one line of status |

- Text stays 2 px from the sides.
- Text that is too long ends in `..`. Shorten it instead: the PC check fails on a cut label.
- The fonts are ASCII only: write "deg" and "us".
- The layout is 128x64. Vertical apps need their own.
