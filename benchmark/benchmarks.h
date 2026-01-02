#ifndef BENCHMARK_BENCHMARKS_H
#define BENCHMARK_BENCHMARKS_H
#include "metrics.h"
#include <time.h>
#include <stdint.h>
#include <unistd.h>
#include "utils.h"

#define BUF_SIZE   (1024 * 1024)            // 1 MB
#define TEST_SIZE  (1024L * 1024L * 1024L)  // 1 GB
#define ALIGNMENT  4096

void sequential_write(int fd, const char *buf, metrics_t *m);
void sequential_read(int fd, char *buf, metrics_t *m);
void random_write(int fd, char *buf, metrics_t *m,long blocks);
void random_read(int fd, char *buf, metrics_t *m,long blocks);
#endif //BENCHMARK_BENCHMARKS_H