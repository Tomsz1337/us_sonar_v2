#ifndef BITE_H
#define BITE_H

#include <stdbool.h>
#include <stdio.h>
// ============================================================
#define LOG_INFO(...)  do { printf(__VA_ARGS__); printf("\r\n"); } while(0)
#define LOG_WARN(...)  do { printf("[WARN] "); printf(__VA_ARGS__); printf("\r\n"); } while(0)
#define LOG_ERROR(...) do { printf("[ERROR] "); printf(__VA_ARGS__); printf("\r\n"); } while(0)

/**
 * @brief Runs sequential Built-In Test Equipment diagnostics across all hardware layers.
 * @return true if all sub-tests passed successfully, false otherwise.
 */
bool BITE_Run_All_Tests(void);
bool BITE_Self_Test_Run(void);
#endif 