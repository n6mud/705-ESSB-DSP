# Run the interactive EQ example

You need Python 3 and a browser with WebAssembly support, such as Edge,
Chrome, Firefox or Safari. The repository includes the compiled EQ module.
The demo plots the frequency response without capturing audio or connecting
to a radio.

## Start the server

Open a terminal in the 705-ESSB-DSP repository. If you downloaded a ZIP,
extract it first. You should see the `examples`, `src` and `docs` folders.

### Windows PowerShell

Adjust the first line if you saved the repository elsewhere.

```powershell
Set-Location C:\Projects\705-ESSB-DSP
python -m http.server 8000 --bind 127.0.0.1 --directory examples
```

If Windows cannot find `python`, try `py -3` in its place.

### macOS or Linux

Run this from the repository root.

```sh
python3 -m http.server 8000 --bind 127.0.0.1 --directory examples
```

## Open the panel

Leave the terminal running and open [http://127.0.0.1:8000/](http://127.0.0.1:8000/)
on the same computer. The server already points to the examples folder.
Use the HTTP link so the browser can load the JavaScript and WebAssembly files.

## Try the controls

[View the default 10-band EQ settings](default-eq.md).

1. Select **10 bands**, then **7**. The starting frequency is 1000 Hz.
2. Raise **Gain** to +6 dB. The curve should peak at 1 kHz.
3. Increase **Q** to narrow the peak. Drag the numbered point left or right
   to change its frequency and up or down to change its gain.
4. Toggle **Bypass** to compare the flat response with your settings.
5. Switch to **5 bands**, then back to **10 bands**. Each profile keeps its
   own edits until you reload the page. **Flatten gain** resets the gains
   in the selected profile while keeping its frequencies and Q values.

## Stop or troubleshoot

- Press **Ctrl+C** in the server terminal to stop it.
- If port 8000 is busy, try the link above first. To run another instance,
  replace 8000 with 8001 in both the command and the browser URL.
- If you see a 404, check that the terminal is in the folder containing
  `examples` and that the command includes `--directory examples`.
- If the panel stays on **Loading EQ**, check that `index.html`, `panel.js`
  and `eq.wasm` are together in `examples`. Reload the HTTP link.
