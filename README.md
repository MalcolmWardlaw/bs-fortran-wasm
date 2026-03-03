# Black-Scholes Option Pricer — Fortran 77 via WebAssembly

A Black-Scholes European option pricing model written in Fortran 77, compiled to WebAssembly and running in the browser.

## How It Works

```
BSCALL.F  →  (f2c)  →  BSCALL.c  →  (emcc)  →  bscall.js + bscall.wasm
 Fortran 77     Fortran-to-C      C source      Emscripten     Browser-ready
```

The Fortran source implements the Black-Scholes (1973) closed-form solution with the Abramowitz & Stegun (1964) cumulative normal approximation. A thin C wrapper (`wrapper.c`) bridges Fortran's pass-by-pointer calling convention to scalar JavaScript-callable exports. Emscripten compiles everything to a ~9 KB `.wasm` binary.

Every numerical result displayed in the browser — call price, put price, d1, d2, N(d1), N(d2), PV(K) — is computed by the original Fortran code running as WebAssembly. The JavaScript layer is purely UI.

## Quick Start

Serve the directory over HTTP and open `black-scholes-fortran.html`:

```bash
python3 -m http.server 8000
# open http://localhost:8000/black-scholes-fortran.html
```

## Files

| File | Purpose |
|------|---------|
| `BSCALL.F` | Fortran 77 source — the original program |
| `f2c.h` | Type definitions required by f2c-generated C |
| `wrapper.c` | C shim exposing `bs_full()` to Emscripten |
| `BSCALL.c` | Auto-generated C (output of f2c) |
| `bscall.js` | Emscripten JS glue |
| `bscall.wasm` | Compiled WebAssembly binary |
| `black-scholes-fortran.html` | Self-contained UI |

## Rebuilding from Source

Requires [f2c](https://www.netlib.org/f2c/) and [Emscripten](https://emscripten.org/):

```bash
f2c BSCALL.F

emcc BSCALL.c wrapper.c -I. -o bscall.js \
  -s EXPORTED_FUNCTIONS='["_bs_call","_bs_put","_bs_full"]' \
  -s EXPORTED_RUNTIME_METHODS='["ccall","cwrap","HEAPF64"]' \
  -s MODULARIZE=1 -s EXPORT_NAME='BSModule' -O2
```

## Reference

Black, F. & Scholes, M. (1973). The Pricing of Options and Corporate Liabilities. *Journal of Political Economy*, 81(3), 637-654.
