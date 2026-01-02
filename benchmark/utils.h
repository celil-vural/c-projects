#ifndef BENCHMARK_UTILS_H
#define BENCHMARK_UTILS_H
#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>
#include <time.h>

void closeFiles(const FILE *files, ...);
static inline uint64_t xorshift64(uint64_t *state) {
    uint64_t x = *state;
    x ^= x << 13;
    x ^= x >> 7;
    x ^= x << 17;
    return *state = x;
}
void fill_random_buffer(void *buf, size_t size, uint64_t *seed);
static inline double timespec_diff(const struct timespec *a,
                                   const struct timespec *b) {
    return (b->tv_sec - a->tv_sec) +
           (b->tv_nsec - a->tv_nsec) / 1e9;
}
#endif //BENCHMARK_UTILS_H