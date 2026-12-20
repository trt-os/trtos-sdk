// POSIX terminal interface over the trtos tty (pty slave) ioctls: struct termios, tcgetattr/tcsetattr/cfmakeraw/tcflush/isatty, winsize,
// and posix_openpt/grantpt/unlockpt/ptsname. Header only (static inline); include it from one source file per program. The POSIX names
// (ICANON, tcgetattr, ...) are deliberately unprefixed: this is the portable layer. Failures return -1 and set `errno` (a variable of this
// header, there is no libc). Values and the struct are Linux's. What the kernel does and does not do: trtos-kernel docs/kernel.md.
#pragma once
#include "trtos_sys.h"

typedef unsigned int tcflag_t, speed_t;
typedef unsigned char cc_t;
#define NCCS TRTOS_NCCS
struct termios { tcflag_t c_iflag, c_oflag, c_cflag, c_lflag; cc_t c_line; cc_t c_cc[NCCS]; };
struct winsize { unsigned short ws_row, ws_col, ws_xpixel, ws_ypixel; };
__attribute__((unused)) static int errno;

#define IGNBRK TRTOS_IGNBRK
#define BRKINT TRTOS_BRKINT
#define IGNPAR TRTOS_IGNPAR
#define PARMRK TRTOS_PARMRK
#define INPCK TRTOS_INPCK
#define ISTRIP TRTOS_ISTRIP
#define INLCR TRTOS_INLCR
#define IGNCR TRTOS_IGNCR
#define ICRNL TRTOS_ICRNL
#define IXON TRTOS_IXON
#define IXOFF TRTOS_IXOFF
#define OPOST TRTOS_OPOST
#define ONLCR TRTOS_ONLCR
#define OCRNL TRTOS_OCRNL
#define ONOCR TRTOS_ONOCR
#define ONLRET TRTOS_ONLRET
#define CSIZE TRTOS_CSIZE
#define CS8 TRTOS_CS8
#define CSTOPB TRTOS_CSTOPB
#define CREAD TRTOS_CREAD
#define PARENB TRTOS_PARENB
#define HUPCL TRTOS_HUPCL
#define CLOCAL TRTOS_CLOCAL
#define B38400 TRTOS_B38400
#define ISIG TRTOS_ISIG
#define ICANON TRTOS_ICANON
#define ECHO TRTOS_ECHO
#define ECHOE TRTOS_ECHOE
#define ECHOK TRTOS_ECHOK
#define ECHONL TRTOS_ECHONL
#define NOFLSH TRTOS_NOFLSH
#define ECHOCTL TRTOS_ECHOCTL
#define ECHOKE TRTOS_ECHOKE
#define IEXTEN TRTOS_IEXTEN
#define VINTR TRTOS_VINTR
#define VQUIT TRTOS_VQUIT
#define VERASE TRTOS_VERASE
#define VKILL TRTOS_VKILL
#define VEOF TRTOS_VEOF
#define VTIME TRTOS_VTIME
#define VMIN TRTOS_VMIN
#define VSTART TRTOS_VSTART
#define VSTOP TRTOS_VSTOP
#define VSUSP TRTOS_VSUSP
#define VEOL TRTOS_VEOL
#define VREPRINT TRTOS_VREPRINT
#define VDISCARD TRTOS_VDISCARD
#define VWERASE TRTOS_VWERASE
#define VLNEXT TRTOS_VLNEXT
#define VEOL2 TRTOS_VEOL2
#define TCSANOW 0
#define TCSADRAIN 1
#define TCSAFLUSH 2
#define TCIFLUSH TRTOS_TCIFLUSH
#define TCOFLUSH TRTOS_TCOFLUSH
#define TCIOFLUSH TRTOS_TCIOFLUSH
#define TIOCGWINSZ TRTOS_TIOCGWINSZ
#define TIOCSWINSZ TRTOS_TIOCSWINSZ

static inline int trtos_term_ret(int r) { if (r < 0) { errno = -r; return -1; } return r; }
static inline int ioctl(int fd, unsigned request, void *arg) { return trtos_term_ret(SYS(ioctl, fd, request, arg)); }

static inline int tcgetattr(int fd, struct termios *t) { return ioctl(fd, TRTOS_TCGETS, t); }
static inline int tcsetattr(int fd, int when, const struct termios *t) {
    if (when < TCSANOW || when > TCSAFLUSH) { errno = TRTOS_EINVAL; return -1; }
    return ioctl(fd, TRTOS_TCSETS + when, (void *)t);
}
static inline int tcflush(int fd, int queue) { return trtos_term_ret(SYS(ioctl, fd, TRTOS_TCFLSH, queue)); }
static inline int isatty(int fd) { struct termios t; return tcgetattr(fd, &t) == 0; }
static inline void cfmakeraw(struct termios *t) {
    t->c_iflag &= ~(IGNBRK | BRKINT | PARMRK | ISTRIP | INLCR | IGNCR | ICRNL | IXON);
    t->c_oflag &= ~OPOST;
    t->c_lflag &= ~(ECHO | ECHONL | ICANON | ISIG | IEXTEN);
    t->c_cflag = (t->c_cflag & ~(CSIZE | PARENB)) | CS8;
    t->c_cc[VMIN] = 1;
    t->c_cc[VTIME] = 0;
}
static inline int tcgetwinsize(int fd, struct winsize *w) { return ioctl(fd, TIOCGWINSZ, w); }
static inline int tcsetwinsize(int fd, const struct winsize *w) { return ioctl(fd, TIOCSWINSZ, (void *)w); }

// Pseudo-terminal master side. posix_openpt returns the master fd; unlockpt before opening the slave at ptsname().
static inline int posix_openpt(int flags) { return trtos_term_ret(SYS4(openat, TRTOS_AT_FDCWD, "/dev/ptmx", flags, 0)); }
static inline int grantpt(int fd) { return isatty(fd) ? 0 : -1; }    // no permissions to set; checks fd is a pty
static inline int unlockpt(int fd) { int zero = 0; return ioctl(fd, TRTOS_TIOCSPTLCK, &zero); }
// ptsname_r-style: writes "/dev/pts/N" into buf (at least 16 bytes), returns 0 or -1
static inline int ptsname_r(int fd, char *buf, unsigned long len) {
    unsigned n;
    if (len < 16 || ioctl(fd, TRTOS_TIOCGPTN, &n) < 0) { if (len < 16) errno = TRTOS_ERANGE; return -1; }
    const char *p = "/dev/pts/";
    int i = 0;
    for (; p[i]; i++) buf[i] = p[i];
    char d[11];
    int k = 0;
    do { d[k++] = '0' + n % 10; n /= 10; } while (n);
    while (k) buf[i++] = d[--k];
    buf[i] = 0;
    return 0;
}
