#ifndef BENCHMARK_METRICS_H
#define BENCHMARK_METRICS_H
#include <stddef.h>
#include <stdio.h>

typedef struct {
    double min_mb_s;
    double max_mb_s;
    double total_time;
    long   total_bytes;
} metrics_t;

void metrics_init(metrics_t *m);
void metrics_update(metrics_t *m, size_t bytes, double sec);
void metrics_print(const char *title, const metrics_t *m);

#endif //BENCHMARK_METRICS_H