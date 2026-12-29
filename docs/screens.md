# Screens

Every pattern in Ink, drawn by the same code that runs on a Flipper. The data is made up. Each one is a short function in [`gallery/screens.c`](../gallery/screens.c): copy it and replace the data.

See also: [rules](rules.md), [redesigns](redesigns.md).

## Readings

### `gps`

<img src="img/gps.png" width="384" alt="GPS: speed in large digits, position and altitude below">

**Use it for:** several values, one of which people read at a glance.

The one value people look at gets the size. Every other value is a quiet label with its number on the right. Fix time and satellites sit in the header.

**Calls:** `ink_header`, `ink_reading`, `ink_fact`

### `distance`

<img src="img/distance.png" width="384" alt="Distance: 17.2 cm">

**Use it for:** one measurement, taken on demand.

Use a unit that gives short numbers: 17.2 cm, not 0.172 m. The raw value moves to the header.

**Calls:** `ink_header`, `ink_reading`, `ink_keys`

### `dallas`

<img src="img/dallas.png" width="384" alt="Dallas Tester: 117 us tPDL with range, jitter and two checks">

**Use it for:** a measurement with pass or fail checks.

Checks are a mark and a word, so they stay readable without color.

**Calls:** `ink_reading`, `ink_fact`, `ink_check`

### `scanner`

<img src="img/scanner.png" width="384" alt="Scanning: 434.69 MHz with a signal bar and a limit mark">

**Use it for:** a live value compared with a limit.

The mark on the bar is the limit. The arrows in the header say that Up and Down change it.

**Calls:** `ink_header_adjust`, `ink_reading`, `ink_gauge`, `ink_keys`

### `trace`

<img src="img/trace.png" width="384" alt="Geiger: 5303 per minute above a history graph">

**Use it for:** a rate and its recent history.

The graph stays below the number. Pass the whole history: only the newest 64 samples are drawn.

**Calls:** `ink_reading`, `ink_trace`

## Results and errors

### `verdict`

<img src="img/verdict.png" width="384" alt="Check reader: a check mark, Varta reader, Protected mode">

**Use it for:** the outcome of one action.

The badge gives the answer before the words do. OK repeats the action, Right shows more, Left goes back.

**Calls:** `ink_verdict`, `ink_keys`

### `error`

<img src="img/error.png" width="384" alt="No module: check TX and RX, then the 5V wire">

**Use it for:** something failed and the user can fix it.

Name what failed, then what to check. OK tries again.

**Calls:** `ink_verdict`, `ink_keys`

### `list`

<img src="img/list.png" width="384" alt="Results: rows with check, cross and question marks">

**Use it for:** many short results.

Four 12 px rows under a header. Use `Submenu` for menus.

**Calls:** `ink_list_move`, `ink_row`, `ink_scrollbar`

## Your own parts

### `icons`

<img src="img/icons.png" width="384" alt="Filter Scout: rows with the app's own icons, a Guide tab and a status line">

**Use it for:** rows with icons or fonts Ink doesn't have.

Draw each row in black, then `ink_focus` the selected one. The tab names the page Right opens; the line at the bottom is a status, not a key.

**Calls:** `ink_header_tab`, `ink_str_fit`, `ink_focus`, `ink_footer`

### `accounts`

<img src="img/accounts.png" width="384" alt="Passkeys: two-line rows">

**Use it for:** rows with two lines.

`ink_focus` takes any height, here 24 px, so two rows fill the body. The header says which of all rows is selected: `ink_scrollbar` is for 12 px rows.

**Calls:** `ink_header`, `ink_list_move`, `ink_str_fit`, `ink_focus`

### `art`

<img src="img/art.png" width="384" alt="Scan reader: a drawn reader with waves, Waiting, hold Flipper to the reader">

**Use it for:** a picture or an animation that shows what to do.

The app draws the picture, Ink the text beside it.

**Calls:** `ink_verdict_text`, `ink_keys`

## Questions

### `file`

<img src="img/file.png" width="384" alt="Send this file? flipper_share.fap, 38 KB">

**Use it for:** starting something that loses nothing.

The file name comes first and is never split over two lines. Sending is safe, so it sits on OK.

**Calls:** `ink_header`, `ink_glyph`, `ink_str_fit`, `ink_keys`

### `confirm`

<img src="img/confirm.png" width="384" alt="Delete task? Cancel on Left, Delete on Right">

**Use it for:** a risk to one file or record.

Right agrees. OK does nothing here, so pressing it twice in a menu can't delete.

**Calls:** `ink_verdict`, `ink_keys`

### `hold`

<img src="img/hold.png" width="384" alt="Delete folder? Hold Right to delete">

**Use it for:** a big loss: many files, a folder, a whole card, a permanent chip write.

One hold of 1.2 seconds for the whole batch. Letting go cancels. Show how much will be lost.

**Calls:** `ink_verdict`, `ink_keys_hold`, `ink_hold_set`, `ink_hold_progress`

### `hold_ok`

<img src="img/hold_ok.png" width="384" alt="Write? No key for 1 sector, 4 blocks won't be written. Hold OK to write">

**Use it for:** an action that normally runs with OK, when it will leave something out.

Say how much will be missing. A press does nothing, so an extra OK from the screen before can't start it. If something is lost or can't be undone, use `hold` with Right.

**Calls:** `ink_header`, `ink_glyph`, `ink_str_fit`, `ink_check`, `ink_keys_hold_on`, `ink_hold_set`, `ink_hold_progress`

## Waiting and progress

### `waiting`

<img src="img/waiting.png" width="384" alt="Waiting for a sender, with a moving bar">

**Use it for:** work of unknown length.

Say what the user should do meanwhile, here on the other Flipper.

**Calls:** `ink_busy`, `ink_keys`

### `progress`

<img src="img/progress.png" width="384" alt="Receiving: 57 percent, 0:31 left">

**Use it for:** work of known length.

Percent, size and time left. Name the file.

**Calls:** `ink_reading`, `ink_gauge`, `ink_fact`

## Wiring

### `wire`

<img src="img/wire.png" width="384" alt="AVR wiring: pin 2, A7, goes to MOSI">

**Use it for:** connecting a module wire by wire.

The number is the one printed on the case. Solid pins are required, checkered ones optional. The map turns round in left-handed mode.

**Calls:** `ink_wire`, `ink_keys`

### `wires`

<img src="img/wires.png" width="384" alt="AVR wiring: all eight wires in two columns">

**Use it for:** checking the wiring at the end.

Up to eight wires. Optional ones are in brackets.

**Calls:** `ink_wire_all`, `ink_keys`

## Over a running screen

### `pause`

<img src="img/pause.png" width="384" alt="2048: a pause menu over the dimmed board">

**Use it for:** a menu inside a game or a full-screen tool.

Draw the screen as usual, then open the sheet over it.

**Calls:** `ink_fact`, `ink_sheet`, `ink_focus`
