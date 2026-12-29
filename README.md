# 705-ESSB-DSP

A home for portable C implementations of parametric equalization and extended single-sideband (ESSB) voice filtering for amateur radio.

## Project status

The C11 source uses only standard C headers. Link the math library where required.
These portable implementations were written for this project using standard DSP
methods. They have been tested with synthetic signals on a desktop. Radio
integration and RF measurements are pending.

- **Parametric EQ** supports five or ten bands, initially flat. Set each center
  between 40 Hz and 6 kHz and below Nyquist, gain from -18 to +18 dB and Q
  from 0.05 to 10. Allow headroom for boosts. Edits reset band history.
- **SSB** uses a 2,049-tap complex FIR at 16 kHz with 64 ms delay per path.
  Select USB or LSB and a 50 Hz to 4, 5 or 6 kHz passband explicitly. Use
  separate instances for transmit and receive. This direct convolution is
  a reference implementation. Measure CPU load before real-time use.

## Interactive EQ

[Follow the quick-start guide](docs/run-example.md) for Windows, macOS and Linux.

[View the default 10-band EQ settings](docs/default-eq.md).

From the repository root, run `python -m http.server 8000 --bind 127.0.0.1 --directory examples`
and open [the EQ panel](http://127.0.0.1:8000/). The included WebAssembly
module runs the C controls and response calculation at 48 kHz. The preview
does not capture audio or control a radio.

Drag numbered points to change center frequency and gain. The curve shows
the combined response, clipped to the visible +/-18 dB range. Use the numbered
buttons to reach overlapping points. Use sliders, arrow keys or the mouse
wheel for fine adjustments. Five and ten bands have independent settings
for the current session. Bypass applies to both. Flatten resets only the
current profile's gains.

### Native integration

Compile `src/eq_panel.c` with `src/parametric_eq.c`. Initialize an `EqPanel`
with `panel_init(&panel, sample_rate)`. Process samples through
`eq_process(&panel.dsp, sample)`. Serialize edits between audio blocks.
Use `panel_turn` with signed encoder detents and PANEL_BAND, PANEL_HZ,
PANEL_DB or PANEL_Q. One step selects one band, 1 Hz, 0.5 dB or 0.05 Q.
For touch, select a zero-based band with `panel_set` then call `panel_drag`
with normalized coordinates. The x-axis spans 40 to 6000 Hz logarithmically.
Draw the curve from `panel_response` in dB. The host supplies its own display
and hardware drivers. See [the panel test](tests/test_panel.c) for usage.

Rebuild the browser module with Python's ziglang package from the project root:

```sh
python -m ziglang cc -target wasm32-wasi -mexec-model=reactor -Oz -Isrc src/parametric_eq.c src/eq_panel.c examples/browser.c '-Wl,--export=start,--export=panel_read,--export=panel_set,--export=panel_turn,--export=panel_drag,--export=panel_bands,--export=panel_response,--export=panel_bypass' -o examples/eq.wasm
```

## Layout

| Directory | Purpose |
| --- | --- |
| [src](src/) | Parametric EQ and SSB filter implementations and headers |
| [examples](examples/) | Sample programs for configuring filters and processing audio |
| [tests](tests/) | Frequency response, gain and bypass tests |
| [docs](docs/) | API notes, design decisions and measurement procedures |

## License

[MIT](LICENSE) ? Copyright 2026 Craig (N6MUD)
