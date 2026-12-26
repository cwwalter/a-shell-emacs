#ifndef WASI_SHIM_H
#define WASI_SHIM_H
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <limits.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/socket.h>
#ifndef SIGWINCH
#define SIGWINCH 28
#endif
#ifndef SIGTSTP
#define SIGTSTP 20
#endif
#ifndef AF_UNIX
#define AF_UNIX 1
#endif
#ifndef SO_NOSIGPIPE
#define SO_NOSIGPIPE 0
#endif
#ifndef SA_RESTART
#define SA_RESTART 0
struct sigaction { void (*sa_handler)(int); unsigned long sa_mask; int sa_flags; };
__attribute__((weak)) int sigaction(int sig, const struct sigaction *act, struct sigaction *oact) { return 0; }
#endif
#define TCSANOW 0
#define TCSADRAIN 1
#define TCSAFLUSH 2
#define IGNBRK 0x0001
#define BRKINT 0x0002
#define PARMRK 0x0008
#define INPCK 0x0010
#define ISTRIP 0x0020
#define INLCR 0x0040
#define IGNCR 0x0080
#define ICRNL 0x0100
#define IXON 0x0200
#define IXOFF 0x0400
#define IXANY 0x0800
#define IMAXBEL 0x2000
#define OPOST 0x0001
#define ONLCR 0x0002
#define CS8 0x0030
#define CSIZE 0x0300
#define PARENB 0x1000
#define ECHO 0x0008
#define ECHONL 0x0010
#define ICANON 0x0100
#define IEXTEN 0x0400
#define ISIG 0x0080
#define NOFLSH 0x80000000
#define TOSTOP 0x00400000
#define VEOF 0
#define VEOL 1
#define VERASE 3
#define VKILL 5
#define VINTR 8
#define VQUIT 9
#define VSUSP 10
#define VSTART 12
#define VSTOP 13
#define VMIN 16
#define VTIME 17
#define NCCS 32
struct termios { unsigned int c_iflag, c_oflag, c_cflag, c_lflag; unsigned char c_cc[NCCS]; };
__attribute__((weak)) int tcgetattr(int fd, struct termios *t) { return 0; }
__attribute__((weak)) int tcsetattr(int fd, int opt, const struct termios *t) { return 0; }
__attribute__((weak)) void cfmakeraw(struct termios *t) { if (t) { t->c_iflag &= ~(BRKINT|ICRNL|INPCK|ISTRIP|IXON); t->c_oflag &= ~OPOST; t->c_cflag |= CS8; t->c_lflag &= ~(ECHO|ICANON|IEXTEN|ISIG); } }
#define FIONREAD 0x4004667f
#define TIOCGWINSZ 0x40087468
struct winsize { unsigned short ws_row, ws_col, ws_xpixel, ws_ypixel; };
__attribute__((weak)) int ioctl(int fd, unsigned long req, ...) { if (req == FIONREAD) { va_list ap; va_start(ap, req); int *p = va_arg(ap, int *); va_end(ap); if (p) *p = 0; return 0; } if (req == TIOCGWINSZ) { va_list ap; va_start(ap, req); struct winsize *ws = va_arg(ap, struct winsize *); va_end(ap); if (ws) { char *r = getenv("LINES"), *c = getenv("COLUMNS"); ws->ws_row = (r && atoi(r) > 0) ? atoi(r) : 24; ws->ws_col = (c && atoi(c) > 0) ? atoi(c) : 80; } } return 0; }
struct passwd { char *pw_name, *pw_dir, *pw_shell; };
__attribute__((weak)) struct passwd *getpwuid(uid_t uid) { static struct passwd pw; char *h = getenv("HOME"); pw.pw_dir = h ? h : (char *)"."; pw.pw_name = (char *)"user"; pw.pw_shell = (char *)"/bin/sh"; return &pw; }
__attribute__((weak)) struct passwd *getpwnam(const char *n) { return getpwuid(0); }
__attribute__((weak)) uid_t getuid(void) { return 501; }
__attribute__((weak)) uid_t geteuid(void) { return 501; }
__attribute__((weak)) gid_t getgid(void) { return 20; }
__attribute__((weak)) gid_t getegid(void) { return 20; }
__attribute__((weak)) pid_t getppid(void) { return 1; }
__attribute__((weak)) pid_t setsid(void) { return 100; }
__attribute__((weak)) int setpgid(pid_t p, pid_t g) { return 0; }
__attribute__((weak)) int chmod(const char *p, mode_t m) { return 0; }
__attribute__((weak)) int fchmod(int fd, mode_t m) { return 0; }
__attribute__((weak)) int fchown(int fd, uid_t o, gid_t g) { return 0; }
__attribute__((weak)) int chown(const char *p, uid_t o, gid_t g) { return 0; }
__attribute__((weak)) mode_t umask(mode_t m) { return 022; }
__attribute__((weak)) int kill(pid_t pid, int sig) { return 0; }
__attribute__((weak)) int pipe(int *fds) { errno = ENOSYS; return -1; }
__attribute__((weak)) int socketpair(int d, int t, int p, int *sv) { errno = ENOSYS; return -1; }
__attribute__((weak)) ssize_t send(int s, const void *b, size_t l, int f) { errno = ENOSYS; return -1; }
__attribute__((weak)) pid_t fork(void) { errno = ENOSYS; return -1; }
__attribute__((weak)) pid_t vfork(void) { errno = ENOSYS; return -1; }
__attribute__((weak)) int execvp(const char *f, char *const a[]) { errno = ENOSYS; return -1; }
__attribute__((weak)) int execv(const char *p, char *const a[]) { errno = ENOSYS; return -1; }
__attribute__((weak)) int execl(const char *p, const char *a, ...) { errno = ENOSYS; return -1; }
__attribute__((weak)) int execlp(const char *f, const char *a, ...) { errno = ENOSYS; return -1; }
__attribute__((weak)) int dup2(int o, int n) { errno = ENOSYS; return -1; }
__attribute__((weak)) int openpty(int *a, int *b, char *n, struct termios *t, struct winsize *w) { errno = ENOSYS; return -1; }
__attribute__((weak)) int login_tty(int fd) { errno = ENOSYS; return -1; }
__attribute__((weak)) int spawncli(int f, int n) { return 0; }

struct buffer;
__attribute__((weak)) FILE *runopenin(const char *d, char *const a[], pid_t *p, int fl, int fd) { errno = ENOSYS; return NULL; }
__attribute__((weak)) FILE *runopen(const char *d, char *const a[], pid_t *p, int fl) { errno = ENOSYS; return NULL; }
__attribute__((weak)) int runclose(FILE *fp, pid_t p) { return -1; }
__attribute__((weak)) int runbuf(const char *d, char *const a[], struct buffer *b) { errno = ENOSYS; return -1; }


__attribute__((weak)) void err(int eval, const char *fmt, ...) { va_list ap; va_start(ap, fmt); if (fmt) vfprintf(stderr, fmt, ap); va_end(ap); fprintf(stderr, ": %s\n", strerror(errno)); exit(eval); }
__attribute__((weak)) void errx(int eval, const char *fmt, ...) { va_list ap; va_start(ap, fmt); if (fmt) vfprintf(stderr, fmt, ap); va_end(ap); fprintf(stderr, "\n"); exit(eval); }
__attribute__((weak)) void warn(const char *fmt, ...) { va_list ap; va_start(ap, fmt); if (fmt) vfprintf(stderr, fmt, ap); va_end(ap); fprintf(stderr, ": %s\n", strerror(errno)); }
__attribute__((weak)) void warnx(const char *fmt, ...) { va_list ap; va_start(ap, fmt); if (fmt) vfprintf(stderr, fmt, ap); va_end(ap); fprintf(stderr, "\n"); }
__attribute__((weak)) long long strtonum(const char *s, long long minval, long long maxval, const char **errstrp) { char *ep; errno = 0; long long ll = strtoll(s, &ep, 10); if (s == ep || *ep != 0) { if (errstrp) *errstrp = "invalid"; return 0; } if (ll < minval) { if (errstrp) *errstrp = "too small"; return 0; } if (ll > maxval) { if (errstrp) *errstrp = "too large"; return 0; } if (errstrp) *errstrp = NULL; return ll; }
__attribute__((weak)) void *recallocarray(void *ptr, size_t oldnmemb, size_t nmemb, size_t size) { size_t oldsz = oldnmemb * size, newsz = nmemb * size; void *p = realloc(ptr, newsz); if (p && newsz > oldsz) memset((char *)p + oldsz, 0, newsz - oldsz); return p; }
static inline ssize_t wasi_read(int fd, void *buf, size_t n) { ssize_t r = read(fd, buf, n); if (fd == 0 && r > 0) { char *p = (char *)buf; for (ssize_t i = 0; i < r; i++) if (p[i] == 10) p[i] = 13; } return r; }
static inline char *wasi_getenv(const char *n) { char *v = getenv(n); if (v && strcmp(n, "HOME") == 0) { static char hd[512]; snprintf(hd, sizeof(hd), "%s/Documents", v); return hd; } return v; }
#define getenv wasi_getenv
#define read wasi_read
#endif
