#ifndef PSYQ_LIBAPI_H
#define PSYQ_LIBAPI_H

/* BIOS events, memory cards and files. */

#include "types.h"

long CloseEvent(long event);
long EnableEvent(long event);
long OpenEvent(unsigned long desc, long spec, long mode, long (*func)());
long TestEvent(long event);
void FlushCache(void);
void StartCARD(void);
long StopCARD(void);
void _bu_init(void);
void _card_auto(long val);
long _card_info(long chan);
long _card_read(long chan, long block, unsigned char *buf);
int close(int fd);
int delete(char *name);
long format(char *fs);
int read(int fd, void *buf, int n);
int write(int fd, void *buf, int n);

#endif /* PSYQ_LIBAPI_H */
