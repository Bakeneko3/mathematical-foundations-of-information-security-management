#ifndef LOG_H
#define LOG_H

#include <stdio.h>

#ifndef log_fmt
#define log_fmt(fmt) fmt
#endif

#define log_err(fmt, ...) \
    fprintf(stderr, log_fmt(fmt), ##__VA_ARGS__)

#ifdef DEBUG
    #define log_dbg(fmt, ...) \
        fprintf(stderr, log_fmt(fmt), ##__VA_ARGS__)
#else
    #define log_dbg(fmt, ...) do { } while (0)
#endif

#endif /* LOG_H */
