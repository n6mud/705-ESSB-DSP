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

## Layout

| Directory | Purpose |
| --- | --- |
| [src](src/) | Parametric EQ and SSB filter implementations and headers |
| [examples](examples/) | Sample programs for configuring filters and processing audio |
| [tests](tests/) | Frequency response, gain and bypass tests |
| [docs](docs/) | API notes, design decisions and measurement procedures |

## License

[MIT](LICENSE) ? Copyright 2026 Craig (N6MUD)
