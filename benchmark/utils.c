#include "utils.h"

/* ------------------- UTIL ------------------- */

void closeFiles(const FILE *files, ...) {
    va_list args;
    va_start(args, files);
    const FILE *file = files;
    while (file != NULL) {
        fclose((FILE *)file);
        file = va_arg(args, const FILE *);
    }
    va_end(args);
}

void fill_random_buffer(void *buf, const size_t size, uint64_t *seed) {
    uint64_t *p = buf;
    const size_t n = size / sizeof(uint64_t);
    for (size_t i = 0; i < n; i++)
        p[i] = xorshift64(seed);
}
