// Syscall import and wrappers shared by wasm programs. Needs -I build/ for the generated trtos_abi.h.
#pragma once
#include <stdint.h>
#include "trtos_abi.h"

__attribute__((import_module("env"), import_name("trtos_syscall")))
extern int trtos_syscall(int nr, int a, int b, int c, int d, int e);
#define SYS(nr, a, b, c) trtos_syscall(TRTOS_SYS_##nr, (int)(a), (int)(b), (int)(c), 0, 0)
#define SYS4(nr, a, b, c, d) trtos_syscall(TRTOS_SYS_##nr, (int)(a), (int)(b), (int)(c), (int)(d), 0)

struct pollfd { int32_t fd; int16_t events, revents; };   // Linux layout
