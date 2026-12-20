covers: `include/trtos_sys.h` `include/trtos_wm.h` `include/trtos_gfx.h` `include/trtos_font.h` `include/trtos_term.h` `src/trtos_gfx.c` `tools/trtos_flags.py`

# SDK: what every trtos C program shares
Headers and one small library used by the window manager, the toolkit and every application. The syscall numbers come from the `trtos-abi` repo (the generated header `trtos_abi.h`); `trtos-image` builds the whole system from these sources.

## trtos_sys.h
The syscall import (`trtos_syscall`) and the `SYS`/`SYS4` wrappers, and `TRTOS_API`: a library marks what it exports with it; everything else is private. Includes `trtos_abi.h`, which the build generates.

## trtos_wm.h
The window protocol constants (message types, size limits, the title packing helpers `trtos_wm_title_pack`/`unpack`) and `trtos_wm_send_path`. How the window manager uses them is described in the `trtos-wm` repo's `wm.md`; clients are normally written with the toolkit (the `trtui` repo).

## trtos_term.h
The POSIX terminal interface, header only: `struct termios` and `struct winsize` (Linux layout), the flag and `c_cc` constants with their POSIX names, `tcgetattr`, `tcsetattr`, `tcflush`, `cfmakeraw`, `isatty`, `tcgetwinsize`/`tcsetwinsize`, `ioctl`, and the pty master calls `posix_openpt`, `grantpt`, `unlockpt`, `ptsname_r`. These names are unprefixed on purpose (portable code compiles unchanged). Failures return -1 and set the header's own `errno` variable (no libc), so include it from one source file per program. What the tty does is in the `trtos-kernel` repo's `kernel.md`.

## libtrtos_gfx (`include/trtos_gfx.h`)
The 5x7 font (`include/trtos_font.h`: ASCII 32..126, upper and lower case, digits and punctuation; anything else draws as `?`) and drawing over RGBA pixels: `trtos_gfx_row_fill` / `trtos_gfx_row_text` on one row (the window manager composes a screen row at a time) and `trtos_gfx_fill` / `trtos_gfx_text` on a `trtos_gfx_surface`. All clip. `trtos_gfx_text_width` measures. A shared library in `/lib`; `libtrtos_trtui.so` needs it.

## Build flags (`tools/trtos_flags.py`)
`CC` (clang for wasm32, no libc), `SHARED` (a library), `PROGRAM` (a position-independent program that finds its libraries at run time) and `STATIC` (one self-contained file), and `cc(include_dirs, ...)` which runs clang and hides wasm-ld's "not yet stable" warning. Memory is imported and shared, at most 16 MiB. To link a library statically, compile its sources into the program with `STATIC` (`trtos_hello_static` in the test image is built that way).
