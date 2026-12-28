#ifndef STDARG_H
#define STDARG_H

/* every argument takes one word; ap is stepped through its address, so it stays on the stack */
typedef char *va_list;

#define va_start(ap, last) ap = (va_list)(&last + 1)
#define va_arg(ap, type) (*(*(type **)&ap)++)
/* the same step on ap itself, which can then live in a register (the sound library) */
#define va_next(ap, type) (((type *)(ap += sizeof(type)))[-1])

#endif /* STDARG_H */
