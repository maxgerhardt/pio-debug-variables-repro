# PlatformIO VS Code debugger: missing Static and Global variables

A minimal project for the official `ststm32` platform (ST Nucleo-F103RB, STM32Cube) that shows four problems of the PlatformIO debugger's *Variables* panel in VS Code:

| Environment | What's missing | Why |
|---|---|---|
| `nucleo_f103rb` | *Static* is always empty | The adapter matches the frame's file (`src\main.c`) exactly against the ELF FILE symbol, which GCC always names by the base name (`main.c`) |
| `nucleo_f103rb_lto` | *Global* no longer shows `global_var` | With `-flto`, the linker gives unreferenced globals local binding and drops the FILE symbols; the adapter reads the lists from `objdump --syms` |
| `nucleo_f103rb_cpp` | C++: *Static* is empty, *Global* misses `app::ns_global` and `Counter::member` | The adapter skips every mangled (`_Z...`) symbol that is not a function: `_ZL13global_static`, `_ZN3app9ns_globalE`, `_ZN7Counter6memberE` |
| `nucleo_f103rb_fstatic` | A `static` variable inside a function makes *Static* fail as a whole: only an error, no `global_static` | GCC names it `local_static.<number>`; `-var-create` fails for that name, and one failing variable fails the whole list |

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

`nucleo_f103rb_cpp`: *Static* is empty and *Global* has only `global_var`, while *Watch* shows all variables.

![C++ variables missing](images/cpp_vars_bug.png)

`nucleo_f103rb_fstatic`: *Static* shows only the error, `local_static` itself is fine under *Local*.

![Static list fails with a function static](images/local_static_vars.png)

## Workaround for the Static list

```ini
debug_extra_cmds = set filename-display basename
```
