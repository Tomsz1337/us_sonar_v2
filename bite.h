#ifndef BITE_H
#define BITE_H

#include <stdbool.h>

bool BITE_RunSelfTest(void);

#ifdef ENABLE_DIAGNOSTICS
    #include <stdio.h>
    #define LOG_DIAG(fmt, ...) printf("[BITE] " fmt "\n", ##__VA_ARGS__)
#else
    #define LOG_DIAG(fmt, ...) ((void)0)
#endif

#endif 