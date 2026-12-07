# PlatformIO VS Code debugger: missing Static and Global variables

A minimal project for the official `ststm32` platform (ST Nucleo-F103RB, STM32Cube) that shows two problems of the PlatformIO debugger's *Variables* panel in VS Code:

| Environment | What's missing | Why |
|---|---|---|
| `nucleo_f103rb` | *Static* is always empty | The adapter matches the frame's file (`src\main.c`) exactly against the ELF FILE symbol, which GCC always names by the base name (`main.c`) |
| `nucleo_f103rb_lto` | *Global* no longer shows `global_var` | With `-flto`, the linker gives unreferenced globals local binding and drops the FILE symbols; the adapter reads the lists from `objdump --syms` |

GDB knows all variables in both cases: hovering over them and the *Watch* panel show their values.

## Steps

1. Open the folder in VS Code with the PlatformIO extension and connect a Nucleo-F103RB.
2. Select the environment and start debugging (F5).
3. Step a few times and expand *Local*, *Global* and *Static*.

`debug_build_flags = -O0 -g3 -ggdb3` keeps the compiler from optimizing the variables away, so only the adapter's behavior is visible.

## Screenshots

`nucleo_f103rb`: *Static* is empty.

![Static list empty](images/static_vars_dont_show.png)

`nucleo_f103rb_lto`: *Global* has only `g_pfnVectors` left.

![Global list without global_var](images/globals_disappeared.png)

## Workaround for the Static list

```ini
debug_extra_cmds = set filename-display basename
```
