/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Minimal syscall stubs for newlib (nosys.specs)
 * This keeps linking behavior similar to the stock TestDemo project.
 */

#include <sys/stat.h>
#include <errno.h>
#include <unistd.h>

int _close(int file) { (void)file; return -1; }
int _fstat(int file, struct stat *st) { (void)file; st->st_mode = S_IFCHR; return 0; }
int _isatty(int file) { (void)file; return 1; }
int _lseek(int file, int ptr, int dir) { (void)file; (void)ptr; (void)dir; return 0; }
int _read(int file, char *ptr, int len) { (void)file; (void)ptr; (void)len; errno = EINVAL; return -1; }
int _open(const char *name, int flags, int mode) { (void)name; (void)flags; (void)mode; return -1; }
int _write(int file, char *ptr, int len); /* provided in main.c */

void *_sbrk(ptrdiff_t incr)
{
    extern char _end; /* defined by linker */
    static char *heap_end;
    char *prev_heap_end;

    if (heap_end == 0)
        heap_end = &_end;

    prev_heap_end = heap_end;
    heap_end += incr;
    return (void *)prev_heap_end;
}

