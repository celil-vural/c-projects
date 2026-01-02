#include "benchmarks.h"

/* ------------------- BENCHMARKS ------------------- */

void sequential_write(const int fd, const char *buf, metrics_t *m) {
    struct timespec t1, t2;
    long written = 0;

    while (written < TEST_SIZE) {
        clock_gettime(CLOCK_MONOTONIC, &t1);
        const ssize_t w = write(fd, buf, BUF_SIZE);
        clock_gettime(CLOCK_MONOTONIC, &t2);

        if (w != BUF_SIZE) {
            perror("seq write");
            break;
        }

        metrics_update(m, BUF_SIZE, timespec_diff(&t1, &t2));
        written += BUF_SIZE;
    }
}

void sequential_read(const int fd, char *buf, metrics_t *m) {
    struct timespec t1, t2;

    while (1) {
        clock_gettime(CLOCK_MONOTONIC, &t1);
        ssize_t r = read(fd, buf, BUF_SIZE);
        clock_gettime(CLOCK_MONOTONIC, &t2);

        if (r <= 0) break;
        metrics_update(m, r, timespec_diff(&t1, &t2));
    }
}

void random_write(const int fd, char *buf, metrics_t *m, const long blocks) {
    struct timespec t1, t2;
    uint64_t rng = 0xdeadbeef;
    uint64_t seed = 0xabad1dea;

    for (long i = 0; i < blocks; i++) {
        const off_t off = (xorshift64(&rng) % blocks) * BUF_SIZE;
        fill_random_buffer(buf, BUF_SIZE, &seed);

        clock_gettime(CLOCK_MONOTONIC, &t1);
        const ssize_t w = pwrite(fd, buf, BUF_SIZE, off);
        clock_gettime(CLOCK_MONOTONIC, &t2);

        if (w != BUF_SIZE) {
            perror("rand write");
            break;
        }

        metrics_update(m, BUF_SIZE, timespec_diff(&t1, &t2));
    }
}

void random_read(const int fd, char *buf, metrics_t *m, const long blocks) {
    struct timespec t1, t2;
    uint64_t rng = 0x12345678;

    for (long i = 0; i < blocks; i++) {
        const off_t off = (xorshift64(&rng) % blocks) * BUF_SIZE;

        clock_gettime(CLOCK_MONOTONIC, &t1);
        const ssize_t r = pread(fd, buf, BUF_SIZE, off);
        clock_gettime(CLOCK_MONOTONIC, &t2);

        if (r != BUF_SIZE) {
            perror("rand read");
            break;
        }

        metrics_update(m, BUF_SIZE, timespec_diff(&t1, &t2));
    }
}