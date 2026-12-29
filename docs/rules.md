# Rules

## OK picks and runs. Right agrees to a risk. Left or Back gets you out.

The stock delete dialogs already use Right, and ignore OK. Ink does the same wherever something is lost, so people can build a habit.

| A result: OK runs | A risk: Right agrees | A big loss: hold Right |
|---|---|---|
| <img src="img/verdict.png" width="256" alt="Back, Again, More"> | <img src="img/confirm.png" width="256" alt="Cancel, Delete"> | <img src="img/hold.gif" width="256" alt="The bar fills while Right is held"> |

- **In a menu,** OK opens the row, even if it says Delete. The question comes next.
- **On a risky question,** pressing OK does nothing, so pressing it twice can't confirm.
- **The Back key** works on every screen, whether or not a way out is drawn.
- **Labels** say what happens: "Delete", not "OK". Never name a key after another key: "Lower" on Left, not "Down".

## Press or hold?

Go by harm, not by count.

| What is lost | Key |
|---|---|
| Nothing: read, send, measure, try again | OK |
| One file or one record | press Right |
| Many files, a folder, a whole card, a permanent chip write | hold Right once, for all of it |

Never ask for one hold per file, and don't make the hold longer for more files. Show the number and the size instead. A normal action that comes with a warning is held on OK, see below.

## Which key to hold?

| Something is lost: Right | A normal action with a warning: OK |
|---|---|
| <img src="img/hold.png" width="256" alt="Delete folder? Hold Right to delete"> | <img src="img/hold_ok.png" width="256" alt="Write? 4 blocks won't be written. Hold OK to write"> |

- **Right** is for what deletes, wipes or can't be undone, whether or not there is a warning too. The stock apps put Delete there, and `ink_keys_hold` draws it.
- **OK** is for an action that runs with OK when there is no warning. It keeps its key in the whole app, and a press meant for the screen before does nothing.
- **Up and Down** work too, for a warning where OK is taken.
- **Left and Back** always get you out, so never hold them.

## One big thing

<img src="img/gps.png" width="384" alt="One large reading and small facts">

One reading or one verdict per screen. The rest are small facts, label on the left and value on the right.

## Black means a key or the focused row

<img src="img/list.png" width="384" alt="One focused row, state shown with marks">

A black box looks like a button. Show state with a check, a cross or a question mark. In Ink the result badge, the header tab and the pins on the wiring map are solid too, and so are bars and graphs. In your own drawing, a small status label that can't be selected may be filled too.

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
