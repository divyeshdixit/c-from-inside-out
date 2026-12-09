/* canteen_io.h - Safe bounded integer input helper (unlocked in Chapter 12) */
#ifndef CANTEEN_IO_H
#define CANTEEN_IO_H

#include <stdio.h>
#include <stdlib.h>   /* strtol */
#include <limits.h>   /* INT_MIN, INT_MAX */
#include <errno.h>    /* errno, ERANGE */

static int read_int(const char *prompt)
{
    char buf[64];
    for (;;) {
        printf("%s", prompt);
        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            return 0;                       /* Clean exit on EOF */
        }

        char *endptr = NULL;
        errno = 0;
        long val = strtol(buf, &endptr, 10);

        /* Valid if: digits parsed, no overflow, and nothing left but '\n' or '\0' */
        if (endptr != buf && errno != ERANGE &&
            val >= INT_MIN && val <= INT_MAX &&
            (*endptr == '\n' || *endptr == '\0')) {
            return (int)val;
        }
        printf("Invalid number. Please enter digits only.\n");
    }
}

#endif /* CANTEEN_IO_H */
