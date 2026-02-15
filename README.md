# KAORI (Qt/C++)

Desktop AI companion scaffold with transparent overlay UI, screen capture, sidecar bridge, and direct HTTP LLM client.

## Build

```bash
cmake -S . -B build
cmake --build build -j
```

## Run

```bash
./build/kaori
```

## Notes

- Current implementation is Linux-first with safe platform fallbacks on Windows/macOS.
- Global hotkey is currently an abstraction stub (bindings + signal path) and can be swapped with QHotkey/native APIs.
- Python sidecar protocol is implemented in `ai-core/main.py` with JSON Lines over stdin/stdout.
# rin_-cpp
