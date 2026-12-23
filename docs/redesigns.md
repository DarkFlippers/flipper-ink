# Redesigns

What Ink changes in real apps from the [all-the-plugins](https://github.com/xMasterX/all-the-plugins) pack. These are proposals with sample data. Dallas Tester, Varta and GPS are rebuilt, and may differ from the picture; the others are pictures only. Screenshots of other authors' apps are linked, not copied.

Ink started with a look at the code of all 394 apps in the pack:

- **164** draw every screen by hand, with no stock menus or dialogs.
- **99** use the GPIO pins, the largest group.
- **86** different labels are used for the centre button.
- **Confirm** sits on Right in 22 apps and on the centre button in 17.

The counts come from a script reading the source, so treat them as close, not exact.

### Varta

| Today | With Ink |
|---|---|
| <img src="img/before/varta.png" width="384" alt="Varta today"> | <img src="img/verdict.png" width="384" alt="Varta with Ink"> |

The same three keys. The badge makes the outcome readable before the words. The key fob picture is gone.

### Dallas Tester

| Today | With Ink |
|---|---|
| <img src="img/before/dallas.png" width="384" alt="Dallas Tester today"> | <img src="img/dallas.png" width="384" alt="Dallas Tester with Ink"> |

Presence time is what the tool measures, so it leads. Range, jitter (it was "sd"), the sample count and both checks are still there.

### GPS

| Today | With Ink |
|---|---|
| [See the app](https://github.com/xMasterX/all-the-plugins/tree/dev/base_pack/gps_nmea_uart) | <img src="img/gps.png" width="384" alt="GPS with Ink"> |

Seven values had the same weight. Speed is what you read while moving, so it gets the size. Satellites and fix time move to the header.

### Ultrasonic ping

| Today | With Ink |
|---|---|
| [See the app](https://github.com/xMasterX/all-the-plugins/tree/dev/apps_source_code/usping) | <img src="img/distance.png" width="384" alt="Ultrasonic ping with Ink"> |

The distance was in metres with six decimals. Now it is one number in centimetres, and OK has a label.

### Radio Scanner

| Today | With Ink |
|---|---|
| [See the app](https://github.com/xMasterX/all-the-plugins/tree/dev/base_pack/radio_scanner) | <img src="img/scanner.png" width="384" alt="Radio Scanner with Ink"> |

The screen exists to compare the signal with a limit. Four lines of text became one bar with a mark, and the keys now have labels.

### Flipper Share

| Today | With Ink |
|---|---|
| [See the app](https://github.com/xMasterX/all-the-plugins/tree/dev/base_pack/flipper_share) | <img src="img/file.png" width="384" alt="Flipper Share with Ink"> |

The path used to break inside the file name. The name comes first now. Send moves from Right to OK, because sending loses nothing.

### UHF RFID

| Today | With Ink |
|---|---|
| [See the app](https://github.com/xMasterX/all-the-plugins/tree/dev/apps_source_code/uhf_rfid) | <img src="img/error.png" width="384" alt="UHF RFID with Ink"> |

The old text sends you to a git page. The new one names the wires to check. Retry moves from Left to OK, so Left can go back.

### AVR ISP

| Today | With Ink |
|---|---|
| [See the app](https://github.com/xMasterX/all-the-plugins/tree/dev/base_pack/avr_isp_programmer) | <img src="img/wire.png" width="384" alt="AVR ISP with Ink"> |

The wiring was sideways text. Now it is one wire at a time, readable while you hold it, and OK shows them all.

### 2048

| Today | With Ink |
|---|---|
| [See the app](https://github.com/xMasterX/all-the-plugins/tree/dev/base_pack/game_2048) | <img src="img/pause.png" width="384" alt="2048 with Ink"> |

The dimmed board was already good. "Save and exit" is a new row: today Back does it, and nothing says so.

### Geiger

| Today | With Ink |
|---|---|
| [See the app](https://github.com/xMasterX/all-the-plugins/tree/dev/apps_source_code/flipper_geiger) | <img src="img/trace.png" width="384" alt="Geiger with Ink"> |

The rate gets the size, and the graph no longer runs under the text.
